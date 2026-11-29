#include <print>
#include <meta>


int main()
{
    constexpr std::string_view lang = "C++";
    std::println("Hello and welcome to {}!", lang);

    constexpr std::meta::info nice = ^^int;
    std::println("{}", display_string_of(nice));
    
    return 0;
}