#include "wx/core/Optional.hpp"

using namespace wx;

int main() {
	Optional<int> value = 2;
	int x = value.get();
	return 0;
}

