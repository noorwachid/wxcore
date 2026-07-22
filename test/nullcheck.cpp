#include "Wx/Optional.h"

int main() {
	Optional<int> value = 2;
	int x = value.get();
	return 0;
}

