#include "wx/core/Func.hpp"
#include "wx/core/HashTable.hpp"
#include "wx/core/List.hpp"
#include "wx/core/Sort.hpp"
#include "wx/core/String.hpp"
#include "wx/core/Ref.hpp"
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
	if (table.has("four")) {
		printf("got four: %d\n", table.get("four"));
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

