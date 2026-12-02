#include <meta>
#include <print>
#include <span>

#include "Player.hpp"


// BudgetReflection
struct BR
{
    bool BlueprintReadWrite{};
    bool Readable{};
    std::string_view ToolTip{};


    template<std::meta::info Namespace>
        requires (std::meta::is_namespace(Namespace))
    static void ParseNamespace()
    {
        std::println("Parse Namespace {}", std::meta::identifier_of(Namespace));
        std::println("Classes:");

        constexpr std::meta::access_context context = std::meta::access_context::current();

        static constexpr auto members = std::define_static_array(std::meta::members_of(Namespace, context));
        template for(constexpr std::meta::info member : members)
        {
            if constexpr(std::meta::is_class_type(member))
            {
                std::println("-{}", std::meta::identifier_of(member));
            }
        }


        std::println();
        std::println("Inside Classes:");
        template for(constexpr std::meta::info member : members)
        {
            if constexpr(std::meta::is_class_type(member))
            {
                std::println("{}:", std::meta::identifier_of(member));

                static constexpr auto classMembers = std::define_static_array(
                    std::meta::members_of(member, std::meta::access_context::unchecked()));
                template for(constexpr std::meta::info classMember : classMembers)
                {
                    if constexpr(std::meta::is_nonstatic_data_member(classMember))
                    {
                        std::println("Variable: {}", std::meta::display_string_of(classMember));
                    }
                    if constexpr(std::meta::is_function(classMember))
                    {
                        std::println("Function: {}:", std::meta::display_string_of(classMember));
                    }
                }
            }

            std::println();
        }
    }
};


// old p3394r4 namespace example
template<std::meta::info Namespace>
void invoke_all()
{
    template for (constexpr std::meta::info M :
        std::define_static_array(std::meta::members_of(Namespace, std::meta::access_context::current())))
    {
        constexpr std::meta::access_context context = std::meta::access_context::current();

        if constexpr(is_function(M) and identifier_of(M).starts_with("test_"))
        {
            invoke_single_test<M>([:M:]);
        }
        else if constexpr(is_type(M))
        {
            template for (constexpr std::meta::info F :
                std::define_static_array(std::meta::nonstatic_data_members_of(M, context)))
            {
                if constexpr(!std::meta::is_function(F))
                {
                    continue;
                }
            }
            template for (constexpr std::meta::info F : std::define_static_array(std::meta::members_of(M, context)))
            {
                if constexpr(std::meta::is_function(F)
                    && !std::meta::is_static_member(F)
                    && !std::meta::is_special_member_function(F)
                    && !std::meta::is_constructor(F))
                {
                    if constexpr(identifier_of(F).starts_with("test_"))
                    {
                        invoke_single_test<F>([&](auto... args)
                        {
                            typename [:M:] fixture;
                            fixture.[:F:](args...);
                        });
                    }
                }
            }
        }
    }
}

int main()
{
    std::println("Main");

    invoke_all<^^Game>();
    BR::ParseNamespace<^^Game>();
}
