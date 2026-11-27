#include "testing.hpp"
#include "version.hpp"

int main() {
  CHECK(!drt::version().empty());
  TEST_MAIN_END();
}
