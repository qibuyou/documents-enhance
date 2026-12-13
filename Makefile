CC     ?= cc
CFLAGS ?= -O2 -Wall -Wextra
# Where MuPDF is a static library (Debian, Ubuntu) its own dependencies must
# be named; a shared one brings them itself.  libmupdf-third tells which.
ifeq ($(shell $(CC) -print-file-name=libmupdf-third.a),libmupdf-third.a)
MUPDF_LIBS ?= -lmupdf
else
MUPDF_LIBS ?= -lmupdf -lmupdf-third -lfreetype -lharfbuzz -ljbig2dec -ljpeg \
              -lopenjp2 -lgumbo -lmujs -lz -lm
endif

documents-highlight: documents-highlight.c
	$(CC) -std=c11 $(CFLAGS) -o $@ $< $(LDFLAGS) $(MUPDF_LIBS) -lcjson

clean:
	rm -f documents-highlight

.PHONY: clean
