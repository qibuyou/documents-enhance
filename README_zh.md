中文 | [English](README.md)

# documents.el 功能增强

本项目用来增强 [romacs](https://github.com/romacs-org/romacs) 自带的 documents.el，做适当改动优化，采用类 Vim 操作。

| 依赖 | 用途 |
|---|---|
| [MuPDF](https://mupdf.com) 和 [cJSON](https://github.com/DaveGamble/cJSON)（C 库） | 把高亮注释写入 PDF：添加、编辑、删除、列出 |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el)（Elisp 库） | flash 跳转，支持英文字母和中文拼音首字母 |

## 安装及配置

```shell
git clone git@github.com:qibuyou/documents-enhance.git ~/.config/romacs/lisp/documents-enhance
```

在 `~/.config/romacs/init.el` 添加配置：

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

`s` 键还需要 [pinyinlib](https://github.com/cute-jumper/pinyinlib.el)，请另行安装（MELPA 上有）。

### 高亮程序

仓库自带编译好的 `documents-highlight`（x86_64 Linux，在 Ubuntu 24.04 上编译），无需编译，只需安装运行库：

```shell
sudo apt install libcjson1 libfreetype6 libharfbuzz0b libjbig2dec0 libjpeg-turbo8 libopenjp2-7 libgumbo2 libmujs3 zlib1g
```

如需自行编译（Debian / Ubuntu）：

```shell
cd ~/.config/romacs/lisp/documents-enhance
sudo apt install build-essential libmupdf-dev libcjson-dev libfreetype-dev libharfbuzz-dev \
  libjbig2dec0-dev libjpeg-dev libopenjp2-7-dev libgumbo-dev libmujs-dev zlib1g-dev
make -B
```

Makefile 会自动判断 MuPDF 的打包方式。如果 MuPDF 是动态库而链接仍然失败，执行 `make -B MUPDF_LIBS=-lmupdf`。

## `f` 键增强

![demo_flash](assets/demo_flash.gif)

改动了原有的 `f` 键动作：按下 `f` 会在链接及高亮位置显示字母。

## caret 模式及 flash 跳转

![demo_caret](assets/demo_caret.gif)

- `s` 跳转到当前可见的文字，有无光标都可用，支持英文及中文拼音；原来 `s` 的继续搜索改为 `S`
- `c` 显示光标，进入 caret 模式
- 光标可进行 `e`/`w`/`b` 类 Vim 操作
- `C-g` 退出 caret 模式
- `q` 退出 caret 模式

## 从 caret 模式进入 select 模式

![demo_select](assets/demo_select.gif)

- caret 模式下按 `v`，开始选择，光标颜色改变
- 光标可进行 `e`/`w`/`b` 类 Vim 操作
- `C-g` 从 select 模式退回 caret 模式
- `q` 跳过 caret 模式，直接退回原本状态，光标隐藏
- `y` 复制选中文字

## 高亮、注释及反向链接

![demo_highlight](assets/demo_highlight.gif)
![demo_backlink](assets/demo_backlink.gif)

select 模式下可以对选中的文字做高亮或生成反向链接。

- `a h` 高亮注释
- `a e` 编辑高亮注释
- `a d` 删除高亮注释或反向链接（先询问）
- `a l` 列出高亮和反向链接并跳转
- `a y` 高亮选中文字并复制反向链接
- `a Y` 把反向链接发送到最近使用的 Markdown 笔记
- `a o` 打开反向链接所在的笔记
- `a r` 重新读取笔记

`a y` 产生的高亮是临时的，链接贴进笔记并保存后才会保留。

## Markdown 中

- `C-c C-o` 打开光标处的 PDF 链接
