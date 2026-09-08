#include <cstdio>

#include "wx/core/Ref.hpp"
#include "wx/core/Func.hpp"
#include <pthread.h>

using namespace wx;

class Thread: public RefObject {
public:
	Thread(Func<void ()> const& runner): _runner{runner} {
		int result = pthread_create(&_id, nullptr, [](void* ctx) -> void* {
			Thread* object = (Thread*) ctx;
			object->_runner();
			return nullptr;
		}, this);

		if (result != 0) {
			printf("failed to create thread\n");
			return;
		}
	}

	~Thread() {
		pthread_join(_id, nullptr);
	}
private:
	Func<void ()> _runner;
	pthread_t _id;
};

int main() {
	Ref<Thread> t1;

	t1 = new Thread([]() {
		for (int i = 0; i < 100; i++) {
			printf("BACKGROUND THREAD: %d\n", i);
		};
	});

	for (int i = 0; i < 100; i++) {
		printf("MAIN THREAD: %d\n", i);
	};

	return 1;
}
