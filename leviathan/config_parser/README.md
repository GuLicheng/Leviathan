# 组合子解析器

我们的解析器思路主要来源于 `Rust` 的 `winnow/nom`。在命名和功能上最大程度与其保持一致。

## 框架设计

我们的框架主要包含三个部分

1. 解析文本

2. 解析器

3. 错误处理


## 解析文本

目前的文本类型只支持普通的字符/字节流，不支持 `Token` 流。我们提供了一个基本组件 `context`，用户可以直接继承，并且声明 `错误类型`。
```cpp
class Context : public cpp::config::context
{
public:
    using cpp::config::context::context;
    using error_type = cpp::config::context_error;
};
```

> 由于 `C++` 没办法和 `Rust` 一样支持 **context-driven type inference**，所以我们需要提前告诉解析器错误类型。

错误不绑定在解析器实例上。解析器专注解析逻辑，一次解析过程中，**解析文本、错误类型唯一绑定**。


## 错误处理

我们的框架采用错误码而非异常的形式，我们提供了一个 `err_mode` 来辅助我们判断当前的错误类型，结构如下：

```cpp
template <typename Error>
class err_mode
{
    /* Some implementation here */

    /* Whether the error is recoverable */
    bool m_recoverable;
    
    /* The error instance */
    Error m_error;
};

template <typename T, typename E>
using parse_result = std::expected<T, err_mode<E>>;
```

`err_mode` 区分两类错误：

- **可恢复错误**：尝试恢复；恢复失败则停止解析
- **不可恢复错误**：直接终止解析

## 解析器

解析器本质是可调用对象，接收上下文、返回解析结果。

```cpp
class SomeParser
{
    template <typename Context>
    constexpr auto operator()(Context& ctx) const
    {
        using T = ...
        using E = typename Context::error_type;
        using R = parse_result<T, E>;
        // Implementation
    }
};
```


