#pragma once

#include "WxCore/Hash.h"
#include <cassert>
#include <new>

namespace Wx {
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

			Entry const& Get() const {
				Bucket* bucket = _value.buckets + _currentIndex;
				return bucket->entry;
			}

			bool HasNext() const {
				return _currentIndex != -1;
			}

			void Next() {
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
			_storage = CopyStorage(other._storage.capacity, &other._storage);
		}

		HashTable(HashTable&& other) {
			_storage = MoveStorage(&other._storage);
		}

		~HashTable() {
			DeleteStorage(&_storage);
		}

		void operator=(HashTable const& other) {
			if (_storage.buckets == other._storage.buckets) return;
			DeleteStorage(&_storage);
			_storage = CopyStorage(other._storage.capacity, &other._storage);
		}

		void operator=(HashTable&& other) {
			if (_storage.buckets == other._storage.buckets) return;
			DeleteStorage(&_storage);
			_storage = MoveStorage(&other._storage);
		}

		V const& operator[](K const& key) const {
			return *Query(key);
		}

		V& operator[](K const& key) {
			return *Query(key);
		}

		bool Has(K const& key) const {
			return Query(key) != nullptr;
		}

		void Set(K const& key, V const& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				Reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			StoreStorage(&_storage, key, value);
		}

		void Set(K const& key, V&& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				Reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			StoreStorage(&_storage, key, static_cast<V&&>(value));
		}

		V& SetGet(K const& key, V const& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				Reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			return *StoreStorage(&_storage, key, value);
		}

		V& SetGet(K const& key, V&& value) {
			if (_storage.count + 1 > int(_growthFactor * _storage.capacity)) {
				Reserve(_storage.capacity == 0 ? _initialCapacity : _storage.capacity * _capacityMultiplier);
			}
			return *StoreStorage(&_storage, key, static_cast<V&&>(value));
		}

		void Clear() {
			if (_storage.buckets == nullptr) return;
			for (int i = 0; i < _storage.capacity; i++) {
				Bucket& bucket = _storage.buckets[i];
				if (bucket.occupied) {
					bucket.entry.key.~K();
					bucket.entry.value.~V();
				}
			}
			_storage.count = 0;
			_storage.firstIndex = -1;
			_storage.lastIndex = -1;

		}

		void Reserve(int capacity) {
			if (capacity <= _storage.capacity) return;
			Storage newStorage = CopyStorage(capacity, &_storage);
			DeleteStorage(&_storage);
			_storage = newStorage;
		}

		int GetCapacity() const {
			return _storage.capacity;
		}

		int Count() const {
			return _storage.count;
		}

		bool IsEmpty() const {
			return _storage.count == 0;
		}

		Iterator Iterate() const {
			return Iterator(_storage);
		}

		V& Get(K const& key) {
			return *Query(key);
		}

		V const& Get(K const& key) const {
			return *Query(key);
		}

		V* GetOrNull(K const& key) const {
			return Query(key);
		}

	private:
		V* Query(K const& key) const {
			int index = GetHash(key) & (_storage.capacity - 1);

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

		Storage CopyStorage(int capacity, Storage const* oldStorage) {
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
				StoreStorage(&newStorage, oldBucket->entry.key, oldBucket->entry.value);
				oldCurrentIndex = oldBucket->nextIndex;
			}

			return newStorage;
		}

		Storage MoveStorage(Storage* storage) {
			Storage moved = *storage;
			storage->buckets = nullptr;
			storage->capacity = 0;
			storage->count = 0;
			storage->firstIndex = -1;
			storage->lastIndex = -1;
			return moved;
		}

		void DeleteStorage(Storage* storage) {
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

		V* StoreStorage(Storage* storage, K const& key, V const& value) {
			int index = GetHash(key) & (storage->capacity - 1);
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

		V* StoreStorage(Storage* storage, K const& key, V&& value) {
			int index = GetHash(key) & (storage->capacity - 1);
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

	private:
		static constexpr int _initialCapacity = 4;
		static constexpr int _capacityMultiplier = 2;
		static constexpr float _growthFactor = 0.7;

		Storage _storage;
	};
}
