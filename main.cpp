#include <iostream>
#include <meta>
#include <print>
#include <span>

#include <imgui.h>


struct BudgetReflection
{
    bool BlueprintReadWrite{};
    bool Readable{};
    std::string_view ToolTip{};


    template<std::meta::info Namespace>
        requires (std::meta::is_namespace(Namespace))
    static void ParseNamespace()
    {
        std::println("Parse Namespace {}", std::meta::identifier_of(Namespace));


        constexpr std::meta::access_context context = std::meta::access_context::current();


        static constexpr auto members = std::define_static_array(std::meta::members_of(Namespace, context));
        template for(constexpr std::meta::info member : members)
        {
            if constexpr(std::meta::is_variable(member))
            {
                std::println("Variable: {}", std::meta::identifier_of(member));
            }

            if constexpr(std::meta::is_type(member) && std::meta::is_class_type(member))
            {
                std::println("Class: {}", std::meta::identifier_of(member));
            }
        }


        std::println();
        std::println();
        std::println("Inside Classes:");
        template for(constexpr std::meta::info member : members)
        {
            std::println();
            if(std::meta::is_type(member) && !std::meta::is_complete_type(member))
            {
                std::println("{} is an incomplete type", std::meta::identifier_of(member));
            }

            // incomplete type added (edge case)
            if constexpr(std::meta::is_type(member) && std::meta::is_complete_type(member) &&
                std::meta::is_class_type(member))
            {
                std::println("{}:", std::meta::identifier_of(member));

                static constexpr auto classMembers =
                        std::define_static_array(std::meta::members_of(member, std::meta::access_context::unchecked()));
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
        }
    }
};

namespace NamespaceTest
{
    class FooClass {};

    class BarClass {};

    class IncompleteClass;

    int FuzzInteger{};
    FooClass FooClassObject{};
}

int main()
{
    std::println("Main");

    BudgetReflection::ParseNamespace<^^NamespaceTest>();
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
}
