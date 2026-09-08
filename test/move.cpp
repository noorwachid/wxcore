#include "wx/core/List.hpp"
#include "wx/core/HashTable.hpp"
#include "wx/core/Optional.hpp"
#include <cstdio>

using namespace wx;

struct Dummy {
	Dummy(): value{0} {
		printf("default ctor\n");
	}
	Dummy(int value): value{value} {
		printf("init ctor\n");
	}
	Dummy(Dummy const& o) {
		printf("copy ctor\n");
	}
	Dummy(Dummy&& o) {
		printf("move ctor\n");
	}
	void operator=(Dummy const& o) {
		printf("copy assign\n");
	}
	void operator=(Dummy&& o) {
		printf("move assign\n");
	}
	friend bool operator==(Dummy const& a, Dummy const& b) {
		return a.value == b.value;
	}
	~Dummy() {
		printf("dtor\n");
	}
	int value;
};

Uint32 hash(Dummy d) {
	return hash(d.value);
}

void test() {
	printf("--- list ---\n");
	List<Dummy> list;
	list.append(Dummy());

	printf("--- hashtable ---\n");
	HashTable<int, Dummy> table;
	table.set(1, Dummy());

	printf("--- optional ---\n");
	Optional<Dummy> dummy = Dummy();

	printf("---\n");
}

int main() {
	test();
	return 0;
}
