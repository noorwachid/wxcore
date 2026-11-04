#include "wx/core/String.hpp"
#include "wx/core/Conv.hpp"
#include <stdio.h>
#include "wx/core/Printer.hpp"

int main() {
	wx::print("1 + 2 = {}!", 1 + 2);
	return 0;
}
