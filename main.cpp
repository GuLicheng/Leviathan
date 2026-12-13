
#include <iostream>
#include <leviathan/extc++/meta.hpp>
#include <leviathan/config_parser/core/parsers.hpp>
#include <leviathan/config_parser/core/context.hpp>

class RA2Ini
{
    // [section]
    struct Section { std::string name; };

    // [section1]:[section2]
    struct SectionExtend { std::string base; std::string derived; };

    // key=value
    struct KeyValue { std::string key; std::string value; };

    // +=value
    struct KeyValueExtend { std::string value; };

    using Entry = std::variant<Section, SectionExtend, KeyValue, KeyValueExtend>;

    using ParseResult = cpp::config::parse_result<Entry>;

public:

    constexpr RA2Ini() = default;

    constexpr RA2Ini(const char* file_path) 
    {
        // Initialize the parser with the given file path
    }
};

int main() {
    return 0;
}