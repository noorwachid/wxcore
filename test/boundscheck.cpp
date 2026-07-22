#include "Wx/List.h"

int main() {
	List<int> list;
	list.append(1);
	list.append(2);
	list.append(3);

	int x = list[3];
	return 0;
}
