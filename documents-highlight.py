#!/usr/bin/env python3
"""Read and write the highlight annotations of a PDF, for documents-highlight.el.

A JSON request on stdin, a JSON answer on stdout.  Pages count from 1 and a
rectangle is [x0, y0, x1, y1] in points from the top left of the page as shown.
Changes are appended to the file (an incremental save): what it held stays.
"""
import json
import sys

import pymupdf


def highlights(page):
    return [a for a in page.annots() if a.type[0] == pymupdf.PDF_ANNOT_HIGHLIGHT]


def shown_rects(page, annot):
    """The boxes an annotation marks, as the page is shown."""
    points = annot.vertices or []
    quads = [pymupdf.Quad(points[i:i + 4]).rect for i in range(0, len(points) - 3, 4)]
    return [list(rect * page.rotation_matrix) for rect in quads or [annot.rect]]


def listing(doc):
    return [{"page": page.number + 1, "id": a.xref, "rects": shown_rects(page, a),
             "contents": a.info.get("content", "")}
            for page in doc for a in highlights(page)]


def find(doc, number, xref):
    page = doc[number - 1]
    for annot in highlights(page):
        if annot.xref == xref:
            return page, annot
    raise ValueError("That highlight is no longer in the file")


def change(doc, request):
    op = request["op"]
    if op == "add":
        for passage in request["passages"]:
            page = doc[passage["page"] - 1]
            # Annotations are placed on the page unrotated.
            quads = [(pymupdf.Rect(r) * page.derotation_matrix).quad for r in passage["rects"]]
            annot = page.add_highlight_annot(quads=quads)
            annot.set_colors(stroke=request["color"])
            annot.set_info(title=request["author"], content=passage["contents"])
            annot.update()
    elif op == "delete":
        for target in request["targets"]:
            page, annot = find(doc, target["page"], target["id"])
            page.delete_annot(annot)
    elif op == "edit":
        _, annot = find(doc, request["page"], request["id"])
        annot.set_info(content=request["contents"])
        annot.update()
    else:
        raise ValueError("Unknown operation " + op)


def main():
    request = json.load(sys.stdin)
    pymupdf.TOOLS.mupdf_display_errors(False)
    doc = pymupdf.open(request["file"])
    if not doc.is_pdf:
        raise ValueError("Only a PDF can be highlighted")
    if doc.needs_pass and not doc.authenticate(request.get("password") or ""):
        raise ValueError("The password does not open the file")
    if request["op"] == "list":
        return {"highlights": listing(doc)}
    if not doc.can_save_incrementally():
        raise ValueError("The file is damaged and cannot be added to; repair a copy of it first")
    change(doc, request)
    doc.save(request["file"], incremental=True, encryption=pymupdf.PDF_ENCRYPT_KEEP)
    return {"ok": True}


if __name__ == "__main__":
    sys.stdin.reconfigure(encoding="utf-8")
    sys.stdout.reconfigure(encoding="utf-8")
    try:
        answer = main()
    except Exception as error:  # Reported to Lisp, which signals it.
        answer = {"error": str(error)}
    json.dump(answer, sys.stdout)
