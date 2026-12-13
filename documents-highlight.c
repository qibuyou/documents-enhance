/* Read and write the highlight annotations of a PDF, for documents-highlight.el.
 *
 * A JSON request on stdin, a JSON answer on stdout.  Pages count from 1 and a
 * rectangle is [x0, y0, x1, y1] in points from the top left of the page as shown.
 * Changes are appended to the file (an incremental save): what it held stays.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cjson/cJSON.h>
#include <mupdf/fitz.h>
#include <mupdf/pdf.h>

/* MuPDF's messages must not mix with the answer: Lisp reads both streams. */
static void quiet(void *user, const char *message)
{
	(void)user;
	(void)message;
}

/* ---- the request ---- */

static cJSON *field(fz_context *ctx, const cJSON *object, const char *name)
{
	cJSON *item = cJSON_GetObjectItemCaseSensitive(object, name);
	if (!item)
		fz_throw(ctx, FZ_ERROR_GENERIC, "The request has no \"%s\"", name);
	return item;
}

static const char *string_field(fz_context *ctx, const cJSON *object, const char *name)
{
	cJSON *item = field(ctx, object, name);
	if (!cJSON_IsString(item))
		fz_throw(ctx, FZ_ERROR_GENERIC, "\"%s\" is not a string", name);
	return item->valuestring;
}

static float number_at(fz_context *ctx, const cJSON *array, int i)
{
	cJSON *item = cJSON_GetArrayItem(array, i);
	if (!cJSON_IsNumber(item))
		fz_throw(ctx, FZ_ERROR_GENERIC, "A number is missing");
	return (float)item->valuedouble;
}

static int int_field(fz_context *ctx, const cJSON *object, const char *name)
{
	cJSON *item = field(ctx, object, name);
	if (!cJSON_IsNumber(item))
		fz_throw(ctx, FZ_ERROR_GENERIC, "\"%s\" is not a number", name);
	return item->valueint;
}

/* ---- the answer ---- */

static void add_rect(cJSON *rects, fz_rect r)
{
	double v[4] = { r.x0, r.y0, r.x1, r.y1 };
	cJSON_AddItemToArray(rects, cJSON_CreateDoubleArray(v, 4));
}

static void list_page(fz_context *ctx, pdf_document *pdf, int number, cJSON *all)
{
	pdf_page *page = pdf_load_page(ctx, pdf, number);
	fz_try(ctx)
	{
		pdf_annot *annot;
		for (annot = pdf_first_annot(ctx, page); annot; annot = pdf_next_annot(ctx, annot))
		{
			cJSON *one, *rects;
			int i, n;

			if (pdf_annot_type(ctx, annot) != PDF_ANNOT_HIGHLIGHT)
				continue;
			one = cJSON_CreateObject();
			cJSON_AddItemToArray(all, one);
			cJSON_AddNumberToObject(one, "page", number + 1);
			cJSON_AddNumberToObject(one, "id", pdf_to_num(ctx, pdf_annot_obj(ctx, annot)));
			rects = cJSON_AddArrayToObject(one, "rects");
			n = pdf_annot_quad_point_count(ctx, annot);
			for (i = 0; i < n; i++)
				add_rect(rects, fz_rect_from_quad(pdf_annot_quad_point(ctx, annot, i)));
			if (n == 0)
				add_rect(rects, pdf_bound_annot(ctx, annot));
			cJSON_AddStringToObject(one, "contents", pdf_annot_contents(ctx, annot));
		}
	}
	fz_always(ctx)
		fz_drop_page(ctx, &page->super);
	fz_catch(ctx)
		fz_rethrow(ctx);
}

/* ---- changes ---- */

static pdf_page *load_page(fz_context *ctx, pdf_document *pdf, int number)
{
	if (number < 1 || number > pdf_count_pages(ctx, pdf))
		fz_throw(ctx, FZ_ERROR_GENERIC, "There is no page %d", number);
	return pdf_load_page(ctx, pdf, number - 1);
}

static pdf_annot *find(fz_context *ctx, pdf_page *page, int xref)
{
	pdf_annot *annot;
	for (annot = pdf_first_annot(ctx, page); annot; annot = pdf_next_annot(ctx, annot))
		if (pdf_annot_type(ctx, annot) == PDF_ANNOT_HIGHLIGHT &&
			pdf_to_num(ctx, pdf_annot_obj(ctx, annot)) == xref)
			return annot;
	fz_throw(ctx, FZ_ERROR_GENERIC, "That highlight is no longer in the file");
}

/* The matrix from the page unrotated to the page as shown. */
static fz_matrix rotation(fz_context *ctx, pdf_page *page)
{
	int turn = pdf_to_int(ctx, pdf_dict_get_inheritable(ctx, page->obj, PDF_NAME(Rotate)));
	fz_rect shown = pdf_bound_page(ctx, page, FZ_CROP_BOX);
	float w = shown.x1 - shown.x0, h = shown.y1 - shown.y0;

	switch (((turn % 360) + 360) % 360)
	{
	case 90: return fz_make_matrix(0, 1, -1, 0, w, 0);
	case 180: return fz_make_matrix(-1, 0, 0, -1, w, h);
	case 270: return fz_make_matrix(0, -1, 1, 0, 0, h);
	default: return fz_identity;
	}
}

static void add_highlight(fz_context *ctx, pdf_page *page, const cJSON *passage,
	const float color[3], const char *author)
{
	const cJSON *rects = field(ctx, passage, "rects");
	const char *contents = string_field(ctx, passage, "contents");
	int i, n = cJSON_GetArraySize(rects);
	fz_matrix turn = rotation(ctx, page);
	fz_matrix back = fz_invert_matrix(turn);
	fz_quad *quads;
	pdf_annot *annot = NULL;

	if (n < 1)
		fz_throw(ctx, FZ_ERROR_GENERIC, "Nothing to highlight");
	quads = fz_malloc_array(ctx, n, fz_quad);
	fz_var(annot);
	fz_try(ctx)
	{
		for (i = 0; i < n; i++)
		{
			const cJSON *r = cJSON_GetArrayItem(rects, i);
			fz_rect rect = fz_make_rect(number_at(ctx, r, 0), number_at(ctx, r, 1),
				number_at(ctx, r, 2), number_at(ctx, r, 3));
			/* Corners are named as on the unrotated page, so the text's
			 * direction is kept on a turned one. */
			fz_quad quad = fz_quad_from_rect(fz_transform_rect(rect, back));
			quads[i] = fz_transform_quad(quad, turn);
		}
		annot = pdf_create_annot(ctx, page, PDF_ANNOT_HIGHLIGHT);
		pdf_set_annot_quad_points(ctx, annot, n, quads);
		pdf_set_annot_color(ctx, annot, 3, color);
		pdf_set_annot_author(ctx, annot, author);
		pdf_set_annot_contents(ctx, annot, contents);
		pdf_update_annot(ctx, annot);
	}
	fz_always(ctx)
	{
		pdf_drop_annot(ctx, annot);
		fz_free(ctx, quads);
	}
	fz_catch(ctx)
		fz_rethrow(ctx);
}

/* Pages are left to be dropped with the process: it does one request. */
static void change(fz_context *ctx, pdf_document *pdf, const char *op, const cJSON *request)
{
	const cJSON *item;

	if (!strcmp(op, "add"))
	{
		const cJSON *rgb = field(ctx, request, "color");
		const char *author = string_field(ctx, request, "author");
		float color[3];
		int i;

		for (i = 0; i < 3; i++)
			color[i] = number_at(ctx, rgb, i);
		cJSON_ArrayForEach(item, field(ctx, request, "passages"))
			add_highlight(ctx, load_page(ctx, pdf, int_field(ctx, item, "page")),
				item, color, author);
	}
	else if (!strcmp(op, "delete"))
	{
		cJSON_ArrayForEach(item, field(ctx, request, "targets"))
		{
			pdf_page *page = load_page(ctx, pdf, int_field(ctx, item, "page"));
			pdf_delete_annot(ctx, page, find(ctx, page, int_field(ctx, item, "id")));
		}
	}
	else if (!strcmp(op, "edit"))
	{
		pdf_page *page = load_page(ctx, pdf, int_field(ctx, request, "page"));
		pdf_annot *annot = find(ctx, page, int_field(ctx, request, "id"));
		pdf_set_annot_contents(ctx, annot, string_field(ctx, request, "contents"));
		pdf_update_annot(ctx, annot);
	}
	else
		fz_throw(ctx, FZ_ERROR_GENERIC, "Unknown operation %s", op);
}

static void serve(fz_context *ctx, const cJSON *request, cJSON *answer)
{
	const char *file = string_field(ctx, request, "file");
	const char *op = string_field(ctx, request, "op");
	const cJSON *password = cJSON_GetObjectItemCaseSensitive(request, "password");
	fz_document *doc;
	pdf_document *pdf;

	fz_register_document_handlers(ctx);
	doc = fz_open_document(ctx, file);
	pdf = pdf_specifics(ctx, doc);
	if (!pdf)
		fz_throw(ctx, FZ_ERROR_GENERIC, "Only a PDF can be highlighted");
	if (fz_needs_password(ctx, doc) &&
		!fz_authenticate_password(ctx, doc,
			cJSON_IsString(password) ? password->valuestring : ""))
		fz_throw(ctx, FZ_ERROR_GENERIC, "The password does not open the file");

	if (!strcmp(op, "list"))
	{
		cJSON *all = cJSON_AddArrayToObject(answer, "highlights");
		int i, n = pdf_count_pages(ctx, pdf);
		for (i = 0; i < n; i++)
			list_page(ctx, pdf, i, all);
	}
	else
	{
		pdf_write_options options = pdf_default_write_options;

		if (!pdf_can_be_saved_incrementally(ctx, pdf))
			fz_throw(ctx, FZ_ERROR_GENERIC,
				"The file is damaged and cannot be added to; repair a copy of it first");
		change(ctx, pdf, op, request);
		options.do_incremental = 1;
		options.do_encrypt = PDF_ENCRYPT_KEEP;
		pdf_save_document(ctx, pdf, file, &options);
		cJSON_AddTrueToObject(answer, "ok");
	}
}

/* Not inlined, so that fz_try in main cannot clobber its variables. */
#ifdef __GNUC__
__attribute__((noinline))
#endif
static char *read_all(FILE *in)
{
	size_t size = 0, room = 4096;
	char *text = malloc(room);

	while (text)
	{
		size += fread(text + size, 1, room - size - 1, in);
		if (size < room - 1)
			break;
		text = realloc(text, room *= 2);
	}
	if (text)
		text[size] = '\0';
	return text;
}

int main(void)
{
	char *text = read_all(stdin);
	cJSON *request = text ? cJSON_Parse(text) : NULL;
	cJSON *answer = cJSON_CreateObject();
	fz_context *ctx = fz_new_context(NULL, NULL, FZ_STORE_DEFAULT);
	char *out;

	if (!ctx || !answer)
		return 1;
	fz_set_warning_callback(ctx, quiet, NULL);
	fz_set_error_callback(ctx, quiet, NULL);

	fz_try(ctx)
	{
		if (!request)
			fz_throw(ctx, FZ_ERROR_GENERIC, "The request is not JSON");
		serve(ctx, request, answer);
	}
	fz_catch(ctx)
	{
		cJSON_Delete(answer);
		answer = cJSON_CreateObject();
		cJSON_AddStringToObject(answer, "error", fz_caught_message(ctx));
	}

	out = cJSON_PrintUnformatted(answer);
	if (!out)
		return 1;
	fputs(out, stdout);
	/* The process ends here; its memory goes with it. */
	return fflush(stdout) == 0 ? 0 : 1;
}
