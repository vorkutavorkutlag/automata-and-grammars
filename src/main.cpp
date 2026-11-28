#include <array>
#include <constants.hpp>
#include <grammar.hpp>
#include <optional>

using namespace std::string_view_literals;

int main(void) {
  auto res = aag::Grammar::CreateProduction(std::array{"S -> A B|B"sv});
  aag::Grammar::DebugRules(*res);

  return 0;
}