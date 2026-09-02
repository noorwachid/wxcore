#pragma once

#include "wx/core/Hash.hpp"
#include <cassert>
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
				}
			}
			_storage.count = 0;
			_storage.firstIndex = -1;
			_storage.lastIndex = -1;

		}

		void reserve(int capacity) {
			if (capacity <= _storage.capacity) return;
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

	private:
		V* _query(K const& key) const {
			int index = getHash(key) & (_storage.capacity - 1);

			for (int probeDistance = 0; probeDistance < _storage.capacity; probeDistance++) {
				int current = index + probeDistance;
				if (current >= _storage.capacity) {
					current -= _storage.capacity;
				}
				Bucket* bucket = _storage.buckets + current;
				if (bucket->occupied && bucket->entry.key == key) return &bucket->entry.value;
			}

			return nullptr;
		}

		Storage _copyStorage(int capacity, Storage const* oldStorage) {
			Storage newStorage;
			Bucket* newBuckets = (Bucket*) ::operator new(capacity * sizeof(Bucket) * capacity);

			newStorage.buckets = newBuckets;


			for (int i = 0; i < capacity; i++) {
				newBuckets[i].occupied = false;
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
			int index = getHash(key) & (storage->capacity - 1);
			for (int probeDistance = 0; probeDistance < storage->capacity; probeDistance++) {
				int currentIndex = index + probeDistance;
				if (currentIndex >= storage->capacity) {
					currentIndex -= storage->capacity;
				}
				Bucket* bucket = storage->buckets + currentIndex;
				if (!bucket->occupied) {
					bucket->occupied = true;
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
			int index = getHash(key) & (storage->capacity - 1);
			for (int probeDistance = 0; probeDistance < storage->capacity; probeDistance++) {
				int currentIndex = index + probeDistance;
				if (currentIndex >= storage->capacity) {
					currentIndex -= storage->capacity;
				}
				Bucket* bucket = storage->buckets + currentIndex;
				if (!bucket->occupied) {
					bucket->occupied = true;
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
					bucket->entry.key.~K();
					bucket->entry.value.~V();
					storage->count--;
					return;
				}
			}
			return;
		}

	private:
		static constexpr int _initialCapacity = 4;
		static constexpr int _capacityMultiplier = 2;
		static constexpr float _growthFactor = 0.7;

		Storage _storage;
	};
}
