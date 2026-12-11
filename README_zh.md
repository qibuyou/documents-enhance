中文|[English](README.md)

# documents.el功能增强

本项目用来增强[romacs](https://github.com/romacs-org/romacs)自带的documents.el，做适当改动优化，采用类vim操作。

| 依赖                                                                 | 用途                                       |
|----------------------------------------------------------------------|--------------------------------------------|
| [PyMuPDF](https://github.com/pymupdf/PyMuPDF)（Python 库）           | 把高亮注释写入 PDF：添加、编辑、删除、列出 |
| [pinyinlib](https://github.com/cute-jumper/pinyinlib.el)（Elisp 库） | flash 跳转，支持英文字母和中文拼音首字母   |

## 安装及配置

```shell
git clone git@github.com:qibuyou/documents-enhance.git ~/.config/romacs/lisp/ 
```
在 ~/.config/romacs/init.el 添加配置。

```elisp
(add-to-list 'load-path (locate-user-emacs-file "lisp/documents-enhance"))
(with-eval-after-load 'documents
  (require 'documents-night-mode)
  (require 'documents-caret)
  (require 'documents-highlight)
  (require 'documents-flash))
```

## `f`键增强

![demo_flash](assets/demo_flash.gif)

改动原有的`f`键动作,现在按下f键可以在link及高亮位置显示字母。

## caret模式及flash跳转

![demo_caret](assets/demo_caret.gif)

- `s`键跳转到当前可见的文字，有无光标都可用，支持英文及中文拼音；原来 `s` 的继续搜索改为 `S`
- `c`键按下后光标显化，进入caret模式。
- 光标可进行`e`/`w`/`b`类vim操作
- `C-g` 退出caret模式
- `q`键 退出caret模式  

## caret模式进入select模式

![demo_select](assets/demo_select.gif)

- caret模式下按下`v`键，光标颜色改变
- 光标可进行`e`/`w`/`b`类vim操作
- `C-g` select退回caret模式
- `q`键 直接略过caret模式，直接退回原本状态,光标隐藏
- `y`键 复制
  
## 高亮和注释

![demo_highlight](assets/demo_highlight.gif)

select模式可以对选中词进行高亮。

- `a d` 删除高亮注释
- `a e` 编辑高亮注释
- `a h` 高亮注释
- `a l` 跳转高亮
