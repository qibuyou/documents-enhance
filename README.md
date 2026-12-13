English | [中文](README_zh.md)

# documents.el Enhancements

This project enhances the `documents.el` that ships with [romacs](https://github.com/romacs-org/romacs), with some changes and improvements and Vim-like operations.

| Dependency                                                                               | Used for                                                               |
|------------------------------------------------------------------------------------------|------------------------------------------------------------------------|
| [MuPDF](https://mupdf.com) and [cJSON](https://github.com/DaveGamble/cJSON) (C libraries) | Writing highlight annotations into the PDF: add, edit, delete and list |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el) (Elisp library)                  | Flash jump by English letters or Chinese Pinyin initials               |

## Installation and Configuration

```shell
git clone git@github.com:qibuyou/documents-enhance.git ~/.config/romacs/lisp/documents-enhance
```

Add the following to `~/.config/romacs/init.el`:

```elisp
(add-to-list 'load-path (locate-user-emacs-file "lisp/documents-enhance"))
(with-eval-after-load 'documents
  (require 'documents-night-mode)
  (require 'documents-caret)
  (require 'documents-highlight)
  (require 'documents-flash)
  (require 'documents-backlink)
  (setq documents-backlink-directory "~/notes/"))
```

`s` also needs [pinyinlib](https://github.com/cute-jumper/pinyinlib.el), which is installed separately (available on MELPA).

### Highlight program

The repository includes a prebuilt `documents-highlight` for x86_64 Linux, built on Ubuntu 24.04. It needs no compiling, only these runtime libraries:

```shell
sudo apt install libcjson1 libfreetype6 libharfbuzz0b libjbig2dec0 libjpeg-turbo8 libopenjp2-7 libgumbo2 libmujs3 zlib1g
```

To build it yourself (Debian / Ubuntu), run this in the cloned directory:

```shell
cd ~/.config/romacs/lisp/documents-enhance
sudo apt install build-essential libmupdf-dev libcjson-dev libfreetype-dev libharfbuzz-dev \
  libjbig2dec0-dev libjpeg-dev libopenjp2-7-dev libgumbo-dev libmujs-dev zlib1g-dev
make -B
```

The Makefile detects how MuPDF is packaged. If linking still fails where MuPDF is a shared library, run `make -B MUPDF_LIBS=-lmupdf`.

## Enhanced `f` Key

![demo_flash](assets/demo_flash.gif)

The original behaviour of `f` has changed: pressing `f` now shows letter labels on links and highlights.

## Caret Mode and Flash Jump

![demo_caret](assets/demo_caret.gif)

- `s` jumps to text in view, with or without the caret, matching English or Chinese Pinyin. Search again, formerly on `s`, is now `S`
- `c` shows the caret and enters caret mode
- Move the caret with Vim-style `e`/`w`/`b`
- `C-g` leaves caret mode
- `q` leaves caret mode

## Select Mode from Caret Mode

![demo_select](assets/demo_select.gif)

- `v` in caret mode starts selecting; the caret changes colour
- Move the caret with Vim-style `e`/`w`/`b`
- `C-g` goes from select mode back to caret mode
- `q` skips caret mode and returns straight to the normal view, hiding the caret
- `y` copies the selection

## Highlights, Annotations and Backlinks

![demo_highlight](assets/demo_highlight.gif)
![demo_backlink](assets/demo_backlink.gif)

In select mode, you can highlight the selected text or make a backlink to it.

- `a h` highlight and annotate
- `a e` edit a highlight's note
- `a d` delete a highlight or backlink (asks first)
- `a l` list highlights and backlinks, and go to one
- `a y` highlight the selection and copy a backlink to it
- `a Y` send the backlink straight to the last Markdown note used
- `a o` open the note behind a backlink
- `a r` reread the notes

A highlight made with `a y` is temporary until a saved note holds its link.

## In Markdown

- `C-c C-o` opens the PDF link at point
