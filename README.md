English | [中文](README_zh.md)

# Documents-mode Enhancements

This project enhances the Documents-mode that ships with [romacs](https://github.com/romacs-org/romacs), with some modifications and improvements and Vim-like operations.

| Dependency                                                               | Used for                                                               |
|--------------------------------------------------------------------------|------------------------------------------------------------------------|
| [PyMuPDF](https://github.com/pymupdf/PyMuPDF) (Python library)           | Writing highlight annotations into the PDF: add, edit, delete and list |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el) (Elisp library) | Flash jump by English letters or Chinese Pinyin initials               |

## Installation and Configuration

```shell
git clone git@github.com:qibuyou/documents-enhance.git ~/.config/romacs/lisp/
```

Add the following to `~/.config/romacs/init.el`:

```elisp
(add-to-list 'load-path (locate-user-emacs-file "lisp"))
(with-eval-after-load 'documents
  (require 'documents-night-mode)
  (require 'documents-caret)
  (require 'documents-highlight)
  (require 'documents-flash))
```

## Enhanced `f` Key

![demo_flash](assets/demo_flash.gif)

The original behaviour of `f` has changed: pressing `f` now shows letter labels on links and highlights.

## Caret Mode and Flash Jump

![demo_caret](assets/demo_caret.gif)

- `s` jumps to text in view, with or without the caret, matching English or Chinese Pinyin. Search again, formerly on `s`, is now `S`
- Press `c` to show the caret and enter caret mode.
- Move the caret with Vim-style `e`/`w`/`b`
- `C-g` leaves caret mode
- `q` leaves caret mode

## Select Mode from Caret Mode

![demo_select](assets/demo_select.gif)

- Press `v` in caret mode to start selecting; the caret changes colour
- Move the caret with Vim-style `e`/`w`/`b`
- `C-g` ends the selection and returns to caret mode
- `q` leaves directly, skipping caret mode: you return to the normal view and the caret is hidden
- `y` copy
  
## Highlights and Annotations

![demo_highlight](assets/demo_highlight.gif)

In select mode, you can highlight the selected text.

- `a d` delete a highlight
- `a e` edit a highlight's note
- `a h` highlight the selection
- `a l` go to a highlight
