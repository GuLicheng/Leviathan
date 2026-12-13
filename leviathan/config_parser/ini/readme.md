# INI 解析器

为了支持 `Ares` 平台 `ini` 结构，我们增加了以下语法：

- `+= append-assign` 给当前的 `section` 增加一条无键语义
- `[section1]:[section2]` 直接继承 `section2` 全部内容

我们将修改后的 `bnf` 列出来：

```bnf

ini-file        ::= ( ini-line )* EOF
ini-line        ::= WS* ( section | assignment | append-assign | comment | empty-line ) WS* EOL

empty-line      ::= WS*
comment         ::= ( ";" | "#" ) [ comment-text ]
comment-text    ::= ( ! EOL )*

section         ::= "[" section-name ( ":" section-name )? "]" [ WS ] [ inline-comment ]
section-name    ::= ( ! ( "]" | ":" | ";" | EOL ) )+
inline-comment  ::= ( ";" | "#" ) ( ! EOL )*

assignment      ::= key WS* "=" WS* [ value-body ] [ inline-comment ]
append-assign   ::= key WS* "+=" WS* [ value-body ] [ inline-comment ]
key             ::= key-char+
key-char        ::= [a-zA-Z0-9_.]

value-body      ::= value-char+
value-char      ::= ( ! ( WS+ ( ";" | "#" | EOL ) | ";" | "#" | EOL ) )

WS              ::= ( " " | "\t" )+
EOL             ::= "\r\n" | "\n" | "\r"

```