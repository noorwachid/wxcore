#include "wx/core/func.hpp"
#include "wx/core/hashtable.hpp"
#include "wx/core/list.hpp"
#include "wx/core/sort.hpp"
#include "wx/core/string.hpp"
#include "wx/core/ref.hpp"
#include <cstdio>

using namespace wx;

struct Dummy: public RefObject {
	Dummy() {
		printf("dummy: created\n");
	}

	~Dummy() {
		printf("dummy: destroyed\n");
	}
};

void run() {
	List<String> messages;

	messages.append("hello");
	messages.append("darkness");
	messages.append("my");
	messages.append("old");
	messages.append("friend");

	for (int i = 0; i < messages.count(); i++) {
		printf("- %s\n", messages[i].cptr());
	}

	HashTable<String, int> table;
	table.set("one", 1);
	table.set("two", 2);
	table.set("three", 3);
	table.set("four", 4);

	for (auto it = table.iterate(); it.hasNext(); it.next()) {
		printf("%s: %d\n", it.get().key.cptr(), it.get().value);
	}

	Ref<Dummy> dummy = new Dummy();
	Ref<Dummy> ref = dummy;

	Func<void ()> callback = []() {
		printf("callback\n");
	};

	callback();
	callback();
	callback();

	sort<String>(messages, [](String const& a, String const& b) { return a.compare(b); });
	for (int i = 0; i < messages.count(); i++) {
		printf("- %s\n", messages[i].cptr());
	}
}

int main() {
	run();
	return 0;
}

