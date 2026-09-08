#include "wx/core/HashTable.hpp"
#include "wx/core/String.hpp"
#include <cstdio>

using namespace wx;

void debug(HashTable<String, int>& table) {
	printf("[USER]\n");
	for (auto i = table.iterate(); i.hasNext(); i.next()) {
		printf("%s: %d\n", i.get().key.cptr(), i.get().value);
	}
	printf("\n");
	table.debug();
	printf("\n");
}

int main() {
	HashTable<String, int> table;
	table.set("one", 1);
	table.set("two", 2);
	table.set("three", 3);
	table.set("four", 4);
	table.set("five", 5);
	table.set("six", 6);
	table.set("seven", 7);
	table.set("eight", 8);
	table.set("nine", 9);
	table.set("ten", 10);
	table.set("eleven", 11);
	table.set("twelve", 12);
	table.set("thirteen", 13);
	table.set("fourteen", 14);
	table.set("fifteen", 15);
	debug(table);

	table.remove("nine");
	debug(table);

	return 0;
}
