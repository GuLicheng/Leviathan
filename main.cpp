
#include <iostream>
#include <leviathan/extc++/meta.hpp>

struct Interface
{
    template <typename Self>
    void SayHello(this Self&& self) {
        constexpr auto name = cpp::refl::member_named(^^Self, "name");
        std::cout << "Hello from " << self.[:name:] << std::endl;
        std::cout << "Hello from " << display_string_of(^^Self) << std::endl;
    }
};

class MyClass : public Interface
{
protected:

    std::string name;
public:

    MyClass(const std::string& n) : name(n) {}

};


int main() {
    MyClass obj("World");
    obj.SayHello();
    return 0;
}