中文 | [English](README.md)

# documents.el 功能增强

增强 [romacs](https://github.com/romacs-org/romacs) 自带的 `documents.el`：用类 Vim 的按键在 PDF 里移动、选词、高亮，并在 PDF 和 Markdown 笔记之间建立反向链接，全程不用鼠标。

## 功能

- **caret 模式**：在页面文字里移动光标、选择和复制
- **flash 跳转**：按字母跳到链接、高亮、反向链接或任意可见文字
- **高亮注释**：写入 PDF 文件，其他阅读器也能看到
- **反向链接**：笔记链接到哪段文字，PDF 上就标出哪段，不修改 PDF
- **搜索预览**：列出全部匹配项，边选边看页面
- **夜间模式**：页面明暗反转，保留色相

## 依赖

| 依赖 | 用途 |
|---|---|
| [MuPDF](https://mupdf.com)、[cJSON](https://github.com/DaveGamble/cJSON)（C 库） | 编译高亮程序，把注释写入 PDF |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el)（Elisp 库，MELPA，**可选**） | 安装后 `s` 跳转还能按拼音首字母匹配中文 |

## 安装

### 1. 克隆

```shell
git clone https://github.com/qibuyou/documents-enhance.git ~/.config/romacs/lisp/documents-enhance
```

### 2. 编译高亮程序

Debian / Ubuntu：

```shell
sudo apt install build-essential libmupdf-dev libcjson-dev libfreetype-dev libharfbuzz-dev \
  libjbig2dec0-dev libjpeg-dev libopenjp2-7-dev libgumbo-dev libmujs-dev zlib1g-dev
cd ~/.config/romacs/lisp/documents-enhance
make
```

其他发行版请安装 MuPDF 和 cJSON 的开发包后执行 `make`。Makefile 会自动判断 MuPDF 是静态库还是动态库；如果是动态库而链接仍然失败，执行 `make MUPDF_LIBS=-lmupdf`。

系统升级 MuPDF 后，用 `make -B` 重新编译。

### 3. 配置

在 `~/.config/romacs/init.el` 中添加：

```elisp
(add-to-list 'load-path (locate-user-emacs-file "lisp/documents-enhance"))
(with-eval-after-load 'documents
  (require 'documents-night-mode)
  (require 'documents-caret)
  (require 'documents-highlight)
  (require 'documents-flash)
  (require 'documents-backlink)
  (setq documents-backlink-directory "~/notes/"))  ; 笔记目录，包含子目录
```

如果希望启动后不打开 PDF 也能从笔记里跳转并定位，在上面这段之后加一行 `(require 'documents)`。

## flash 跳转

![demo_flash](assets/demo_flash.gif)

| 按键 | 作用 |
|---|---|
| `f` | 给链接、高亮、反向链接标上字母 |
| `s` | 跳到视野中的文字；装了 pinyinlib 时支持中文拼音首字母 |
| `S` | 继续上一次搜索（原来的 `s`） |

`f` 的字母按位置和颜色区分：

| 字母 | 位置 | 选中后 |
|---|---|---|
| 链接（红色） | 文字开头 | 打开链接 |
| 高亮（红色） | 文字末尾 | 显示高亮内容 |
| 反向链接（紫色） | 文字末尾 | 预览笔记 |

笔记预览中：`↑` `↓`（或 `j` `k`）滚动，`PageUp` `PageDown`、空格翻页，`o` 或回车打开笔记，`q` 关闭。

## caret 模式

![demo_caret](assets/demo_caret.gif)

按 `c` 进入。

| 按键 | 作用 |
|---|---|
| `h` `j` `k` `l` | 左、下、上、右 |
| `w` `b` `e` | 下一个词、上一个词、词尾 |
| `0` `$` | 行首、行尾 |
| `{` `}` | 上一段、下一段 |
| `q` | 退出 caret 模式 |
| `C-g` | 取消选择；没有选择时退出 |

## 选择模式

![demo_select](assets/demo_select.gif)

| 按键 | 作用 |
|---|---|
| `v` | 开始选择，光标变色 |
| `V` | 按行选择 |
| `o` | 交换选区两端 |
| `y` | 复制 |

## 高亮注释

![demo_highlight](assets/demo_highlight.gif)

先用 `c`、`v` 或鼠标选中文字。

| 按键 | 作用 |
|---|---|
| `a h` | 高亮；`C-u a h` 同时写注释 |
| `a e` | 编辑注释 |
| `a d` | 删除高亮或反向链接（先询问） |
| `a l` | 列出高亮和反向链接，预览并跳转 |

高亮会写进 PDF 文件本身。

## 反向链接

![demo_backlink](assets/demo_backlink.gif)

| 按键 | 作用 |
|---|---|
| `a y` | 高亮选中文字，复制引文和链接；`C-u a y` 只复制链接 |
| `a Y` | 把引文和链接插入最近使用的 Markdown 笔记 |
| `a o` | 打开反向链接所在的笔记；`C-u a o` 从全部中选 |
| `a r` | 重新读取笔记，清除临时高亮 |

在 Markdown 笔记中，`C-c C-o` 打开光标处的链接，跳到对应文字。

链接格式如下，坐标由 `a y` / `a Y` 生成：

```markdown
[书名, p. 3](file:///path/book.pdf#page=3&rect=3,72.0,60.0,140.0,76.0)
```

说明：

- `a y` 的高亮是临时的，链接贴进笔记并保存后才会保留。
- 在笔记里删掉链接并保存，PDF 上的高亮随之消失。
- 链接按文件路径记录，移动或改名 PDF 后需要改链接。

## 搜索

| 按键 | 作用 |
|---|---|
| `C-s` | 搜索；在输入框中按 `C-t` 改为列出全部匹配 |
| `C-t` | 列出全部匹配项（最多 500 条），预览并跳转 |

## 夜间模式

按 `i` 开关。高亮和预览会跟着切换。

## 自定义

| 变量 | 默认值 | 作用 |
|---|---|---|
| `documents-backlink-directory` | `"~/notes/"` | 笔记目录 |
| `documents-backlink-preview` | `t` | `a l` 和搜索列表是否预览页面 |
| `documents-backlink-preview-size` | `(60 . 16)` | 预览最大列数和行数 |
| `documents-highlight-color` | `"#ffd933"` | 新高亮的颜色 |

页面预览需要启用 `romacs-complete-mode`。
