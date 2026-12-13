English | [中文](README_zh.md)

# documents.el Enhancements

Enhancements for the `documents.el` that ships with [romacs](https://github.com/romacs-org/romacs): move, select and highlight in a PDF with Vim-like keys, and link PDFs with Markdown notes in both directions, without the mouse.

## Features

- **Caret mode**: move a caret through the page text, select and copy
- **Flash jump**: type a letter to reach a link, highlight, backlink or any text in view
- **Highlights**: written into the PDF, so other readers show them too
- **Backlinks**: passages your notes link to are marked in the PDF, which is left unchanged
- **Search preview**: list every match and see its page as you choose
- **Night mode**: inverts the lightness of pages and keeps their hues

## Dependencies

| Dependency | Used for |
|---|---|
| [MuPDF](https://mupdf.com), [cJSON](https://github.com/DaveGamble/cJSON) (C libraries) | Building the highlight program, which writes annotations into the PDF |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el) (Elisp library, MELPA, **optional**) | When installed, `s` also matches Chinese by Pinyin initials |

## Installation

### 1. Clone

```shell
git clone https://github.com/qibuyou/documents-enhance.git ~/.config/romacs/lisp/documents-enhance
```

### 2. Build the highlight program

Debian / Ubuntu:

```shell
sudo apt install build-essential libmupdf-dev libcjson-dev libfreetype-dev libharfbuzz-dev \
  libjbig2dec0-dev libjpeg-dev libopenjp2-7-dev libgumbo-dev libmujs-dev zlib1g-dev
cd ~/.config/romacs/lisp/documents-enhance
make
```

On other distributions, install the development packages of MuPDF and cJSON, then run `make`. The Makefile detects whether MuPDF is a static or a shared library. If linking still fails with a shared one, run `make MUPDF_LIBS=-lmupdf`.

After your system upgrades MuPDF, rebuild with `make -B`.

### 3. Configure

Add to `~/.config/romacs/init.el`:

```elisp
(add-to-list 'load-path (locate-user-emacs-file "lisp/documents-enhance"))
(with-eval-after-load 'documents
  (require 'documents-night-mode)
  (require 'documents-caret)
  (require 'documents-highlight)
  (require 'documents-flash)
  (require 'documents-backlink)
  (setq documents-backlink-directory "~/notes/"))  ; your notes, subdirectories included
```

To jump from a note to the exact passage before any PDF has been opened, add `(require 'documents)` after the block above.

## Flash Jump

![demo_flash](assets/demo_flash.gif)

| Key | Action |
|---|---|
| `f` | Label links, highlights and backlinks |
| `s` | Jump to text in view; with pinyinlib, Chinese by Pinyin initials too |
| `S` | Search again (formerly `s`) |

The labels of `f` differ by position and colour:

| Label | Position | When chosen |
|---|---|---|
| Link (red) | Start of the text | Follows the link |
| Highlight (red) | End of the text | Shows the highlight's contents |
| Backlink (purple) | End of the text | Previews the note |

In a note preview: `↑` `↓` (or `j` `k`) scroll, `PageUp` `PageDown` and Space page, `o` or Enter opens the note, `q` closes.

## Caret Mode

![demo_caret](assets/demo_caret.gif)

Press `c` to enter.

| Key | Action |
|---|---|
| `h` `j` `k` `l` | Left, down, up, right |
| `w` `b` `e` | Next word, previous word, end of word |
| `0` `$` | Start of line, end of line |
| `{` `}` | Previous block, next block |
| `q` | Leave caret mode |
| `C-g` | Cancel the selection; with none, leave caret mode |

## Select Mode

![demo_select](assets/demo_select.gif)

| Key | Action |
|---|---|
| `v` | Start selecting; the caret changes colour |
| `V` | Select whole lines |
| `o` | Swap the ends of the selection |
| `y` | Copy |

## Highlights

![demo_highlight](assets/demo_highlight.gif)

First select text with `c` and `v`, or with the mouse.

| Key | Action |
|---|---|
| `a h` | Highlight; `C-u a h` adds a note |
| `a e` | Edit the note |
| `a d` | Delete a highlight or backlink (asks first) |
| `a l` | List highlights and backlinks, preview and go to one |

Highlights are written into the PDF file itself.

## Backlinks

![demo_backlink](assets/demo_backlink.gif)

| Key | Action |
|---|---|
| `a y` | Highlight the selection and copy a quote with a link; `C-u a y` copies the link only |
| `a Y` | Insert the quote and link into the last Markdown note used |
| `a o` | Open the note behind a backlink; `C-u a o` chooses from all |
| `a r` | Reread the notes and drop temporary highlights |

In a Markdown note, `C-c C-o` opens the link at point and goes to the passage.

A link looks like this; `a y` and `a Y` write the coordinates:

```markdown
[book, p. 3](file:///path/book.pdf#page=3&rect=3,72.0,60.0,140.0,76.0)
```

Notes:

- A highlight made by `a y` is temporary until a saved note holds its link.
- Delete the link from the note and save, and the highlight in the PDF goes too.
- Links record the file's path, so update them if you move or rename the PDF.

## Search

| Key | Action |
|---|---|
| `C-s` | Search; `C-t` in the prompt lists every match instead |
| `C-t` | List every match (up to 500), preview and go to one |

## Night Mode

Press `i` to toggle. Highlights and previews follow.

## Customization

| Variable | Default | Effect |
|---|---|---|
| `documents-backlink-directory` | `"~/notes/"` | Where your notes are |
| `documents-backlink-preview` | `t` | Whether `a l` and the search list preview the page |
| `documents-backlink-preview-size` | `(60 . 16)` | Largest preview, in columns and lines |
| `documents-highlight-color` | `"#ffd933"` | Colour of new highlights |

Page previews need `romacs-complete-mode`.
