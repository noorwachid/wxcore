#pragma once

#include "wx/core/Hash.hpp"
#include "wx/core/Assert.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>

namespace wx {
	template <typename K, typename  V>
	class HashTable {
	public:
		struct Entry {
			K key;
			V value;
		};

		struct Bucket {
			Entry entry;
			Uint32 hash;
			bool occupied;
			int previousIndex;
			int nextIndex;
		};

		struct Storage {
			Bucket* buckets;
			int count;
			int capacity;
			int firstIndex;
			int lastIndex;
		};

		class Iterator {
		public:
			Iterator(Storage const& value): _value{value} {
				_currentIndex = _value.firstIndex;
			}

			Entry const& get() const {
				Bucket* bucket = _value.buckets + _currentIndex;
				return bucket->entry;
			}

			bool hasNext() const {
				return _currentIndex != -1;
			}

			void next() {
				_currentIndex = _value.buckets[_currentIndex].nextIndex;
			}

		private:
			int _currentIndex;
			Storage const& _value;
		};

		HashTable() {
			_storage.buckets = nullptr;
			_storage.count = 0;
			_storage.capacity = 0;
			_storage.firstIndex = -1;
			_storage.lastIndex = -1;
		}

		HashTable(HashTable const& other) {
			_storage = _copyStorage(other._storage.capacity, &other._storage);
		}

		HashTable(HashTable&& other) {
			_storage = _moveStorage(&other._storage);
		}

		~HashTable() {
			_deleteStorage(&_storage);
		}

		void operator=(HashTable const& other) {
			if (_storage.buckets == other._storage.buckets) return;
			_deleteStorage(&_storage);
			_storage = _copyStorage(other._storage.capacity, &other._storage);
		}

		void operator=(HashTable&& other) {
			if (_storage.buckets == other._storage.buckets) return;
			_deleteStorage(&_storage);
			_storage = _moveStorage(&other._storage);
		}

		V const& operator[](K const& key) const {
			return *_query(key);
		}

		V& operator[](K const& key) {
			return *_query(key);
		}

		bool has(K const& key) const {
			return _query(key) != nullptr;
		}

		void set(K const& key, V const& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			_storeStorage(&_storage, key, value);
		}

		void set(K const& key, V&& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			_storeStorage(&_storage, key, static_cast<V&&>(value));
		}

		V& setGet(K const& key, V const& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			return *_storeStorage(&_storage, key, value);
		}

		V& setGet(K const& key, V&& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			return *_storeStorage(&_storage, key, static_cast<V&&>(value));
		}

		void remove(K const& key) {
			_dropStorage(&_storage, key);
		}

		void clear() {
			if (_storage.buckets == nullptr) return;
			for (int i = 0; i < _storage.capacity; i++) {
				Bucket& bucket = _storage.buckets[i];
				if (bucket.occupied) {
					bucket.entry.key.~K();
					bucket.entry.value.~V();
					bucket.occupied = false;
					bucket.hash = 0;
				}
			}
			_storage.count = 0;
			_storage.firstIndex = -1;
			_storage.lastIndex = -1;

		}

		void reserve(int capacity) {
			if (capacity <= _storage.capacity) return;
			WX_ASSERT((capacity & (capacity - 1)) != 1, "HashTable capacity must be a power of two");

			Storage newStorage = _copyStorage(capacity, &_storage);
			_deleteStorage(&_storage);
			_storage = newStorage;
		}

		int getCapacity() const {
			return _storage.capacity;
		}

		int count() const {
			return _storage.count;
		}

		bool isEmpty() const {
			return _storage.count == 0;
		}

		Iterator iterate() const {
			return Iterator(_storage);
		}

		V& get(K const& key) {
			return *_query(key);
		}

		V const& get(K const& key) const {
			return *_query(key);
		}

		V* getOrNull(K const& key) const {
			return _query(key);
		}

		void debug() {
			printf("[INTERNAL]\n");
			for (int i = 0; i < _storage.capacity; i++) {
				Bucket& bucket = _storage.buckets[i];
				printf("%d: (%d)", i, bucket.hash & (_storage.capacity - 1));
				if (bucket.occupied) {
					printf(" %s, %d", bucket.entry.key.cptr(), bucket.entry.value);
				}
				printf("\n");
			}
		}

	private:
		V* _query(K const& key) const {
			int index = getHash(key) & (_storage.capacity - 1);

			for (int probeDistance = 0; probeDistance < _storage.capacity; probeDistance++) {
				int current = index + probeDistance;
				if (current >= _storage.capacity) {
					current -= _storage.capacity;
				}
				Bucket* bucket = _storage.buckets + current;
				if (!bucket->occupied) return nullptr; // early return
				if (bucket->entry.key == key) return &bucket->entry.value;
			}

			return nullptr;
		}

		Storage _copyStorage(int capacity, Storage const* oldStorage) {
			Storage newStorage;
			Bucket* newBuckets = (Bucket*) ::operator new(capacity * sizeof(Bucket));

			newStorage.buckets = newBuckets;

			for (int i = 0; i < capacity; i++) {
				newBuckets[i].occupied = false;
				newBuckets[i].hash = 0;
				newBuckets[i].previousIndex = -1;
				newBuckets[i].nextIndex = -1;
			}

			newStorage.buckets = newBuckets;
			newStorage.count = 0;
			newStorage.capacity = capacity;
			newStorage.firstIndex = -1;
			newStorage.lastIndex = -1;

			int oldCurrentIndex = oldStorage->firstIndex;
			while (oldCurrentIndex != -1) {
				Bucket* oldBucket = oldStorage->buckets + oldCurrentIndex;
				_storeStorage(&newStorage, oldBucket->entry.key, oldBucket->entry.value);
				oldCurrentIndex = oldBucket->nextIndex;
			}

			return newStorage;
		}

		Storage _moveStorage(Storage* storage) {
			Storage moved = *storage;
			storage->buckets = nullptr;
			storage->capacity = 0;
			storage->count = 0;
			storage->firstIndex = -1;
			storage->lastIndex = -1;
			return moved;
		}

		void _deleteStorage(Storage* storage) {
			if (storage->buckets == nullptr) return;
			for (int i = 0; i < storage->capacity; i++) {
				Bucket& bucket = storage->buckets[i];
				if (bucket.occupied) {
					bucket.entry.key.~K();
					bucket.entry.value.~V();
				}
			}
			::operator delete(storage->buckets);
			storage->buckets = nullptr;
			storage->capacity = 0;
			storage->count = 0;
			storage->firstIndex = -1;
			storage->lastIndex = -1;
		}

		V* _storeStorage(Storage* storage, K const& key, V const& value) {
			Uint32 hash = getHash(key);
			int index = hash & (storage->capacity - 1);
			for (int probeDistance = 0; probeDistance < storage->capacity; probeDistance++) {
				int currentIndex = index + probeDistance;
				if (currentIndex >= storage->capacity) {
					currentIndex -= storage->capacity;
				}
				Bucket* bucket = storage->buckets + currentIndex;
				if (!bucket->occupied) {
					bucket->occupied = true;
					bucket->hash = hash;
					bucket->nextIndex = -1;  // FIX: terminate properly
					bucket->previousIndex = -1;

					new (&bucket->entry.key) K(key);
					new (&bucket->entry.value) V(value);

					storage->count++;

					if (storage->firstIndex == -1) {
						storage->firstIndex = currentIndex;
						storage->lastIndex = currentIndex;
					} else {
						storage->buckets[storage->lastIndex].nextIndex = currentIndex;
						bucket->previousIndex = storage->lastIndex;
						storage->lastIndex = currentIndex;
					}
					return &bucket->entry.value;
				}
				if (bucket->entry.key == key) {
					bucket->entry.value = value;
					return &bucket->entry.value;
				}
			}
			return nullptr;
		}

		V* _storeStorage(Storage* storage, K const& key, V&& value) {
			Uint32 hash = getHash(key);
			int index = hash & (storage->capacity - 1);
			for (int probeDistance = 0; probeDistance < storage->capacity; probeDistance++) {
				int currentIndex = index + probeDistance;
				if (currentIndex >= storage->capacity) {
					currentIndex -= storage->capacity;
				}
				Bucket* bucket = storage->buckets + currentIndex;
				if (!bucket->occupied) {
					bucket->occupied = true;
					bucket->hash = hash;
					bucket->nextIndex = -1;  // FIX: terminate properly
					bucket->previousIndex = -1;

					new (&bucket->entry.key) K(key);
					new (&bucket->entry.value) V(static_cast<V&&>(value));

					storage->count++;

					if (storage->firstIndex == -1) {
						storage->firstIndex = currentIndex;
						storage->lastIndex = currentIndex;
					} else {
						storage->buckets[storage->lastIndex].nextIndex = currentIndex;
						bucket->previousIndex = storage->lastIndex;
						storage->lastIndex = currentIndex;
					}
					return &bucket->entry.value;
				}
				if (bucket->entry.key == key) {
					bucket->entry.value = static_cast<V&&>(value);
					return &bucket->entry.value;
				}
			}
			return nullptr;
		}

		void _dropStorage(Storage* storage, K const& key) {
			int index = getHash(key) & (storage->capacity - 1);
			for (int probeDistance = 0; probeDistance < storage->capacity; probeDistance++) {
				int currentIndex = index + probeDistance;
				if (currentIndex >= storage->capacity) {
					currentIndex -= storage->capacity;
				}
				Bucket* bucket = storage->buckets + currentIndex;
				if (bucket->occupied && bucket->entry.key == key) {
					if (currentIndex == storage->firstIndex) {
						storage->firstIndex = storage->buckets[storage->firstIndex].nextIndex;
					}
					if (currentIndex == storage->lastIndex) {
						storage->lastIndex = storage->buckets[storage->lastIndex].previousIndex;
					}
					if (bucket->previousIndex != -1) {
						storage->buckets[bucket->previousIndex].nextIndex = bucket->nextIndex;
					}
					if (bucket->nextIndex != -1) {
						storage->buckets[bucket->nextIndex].previousIndex = bucket->previousIndex;
					}
					bucket->occupied = false;
					bucket->hash = 0;
					bucket->entry.key.~K();
					bucket->entry.value.~V();
					storage->count--;
					_repairStorage(storage, currentIndex);
					return;
				}
			}
			return;
		}

		int _distance(int from, int to, int capacity) const {
			if (to >= from) {
				return to - from;
			}
			return capacity - from + to;
		}

		void _repairStorage(Storage* storage, int hole) {
			const int capacity = storage->capacity;

			int current = hole + 1;
			if (current == capacity) {
				current = 0;
			}

			while (storage->buckets[current].occupied) {
				Bucket& bucket = storage->buckets[current];

				int home = bucket.hash & (capacity - 1);

				// Does this entry's probe sequence cross the hole?
				int distanceToHole = _distance(home, hole, capacity);
				int distanceToCurrent = _distance(home, current, capacity);

				if (distanceToHole < distanceToCurrent) {
					// Move current -> hole.
					Bucket* destination = storage->buckets + hole;

					// Save linkage information before overwriting.
					int previousIndex = bucket.previousIndex;
					int nextIndex = bucket.nextIndex;

					memcpy(destination, &bucket, sizeof(Bucket));

					// Fix iteration linked list.
					if (previousIndex != -1) {
						storage->buckets[previousIndex].nextIndex = hole;
					} else {
						storage->firstIndex = hole;
					}

					if (nextIndex != -1) {
						storage->buckets[nextIndex].previousIndex = hole;
					} else {
						storage->lastIndex = hole;
					}

					// The old location becomes the new hole.
					bucket.occupied = false;
					bucket.hash = 0;
					bucket.previousIndex = -1;
					bucket.nextIndex = -1;

					hole = current;
				}

				current++;
				if (current == capacity) {
					current = 0;
				}
			}
		}


	private:
		static constexpr int _initialCapacity = 4;
		static constexpr int _capacityMultiplier = 2;
		static constexpr float _growthFactor = 0.7;

		Storage _storage;
	};
}
