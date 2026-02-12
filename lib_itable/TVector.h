#pragma once
#include <iostream>
#include <stdexcept>
#include <initializer_list>

#define STEP_CAPACITY 15

int find_capacity(int size) {
	return (size + STEP_CAPACITY) / STEP_CAPACITY * STEP_CAPACITY;
}

template <typename T>
class TVector {
	T* _data;
	int _size;
	int _capacity;




public:

	class Iterator {
		T* current;
	public:
		Iterator() : current(nullptr) {};
		Iterator(T* pos) : current(pos) {};
		Iterator(const Iterator& other) : current(other.current) {};

		Iterator& operator=(const Iterator& other) {
			if (this != &other) {
				current = other.current;
			}
			return *this;
		}

		T& operator*() {
			if (current == nullptr) {
				throw std::logic_error("currernt is 0");
			}
			return *current;
		}

		bool operator==(const Iterator& other) const {
			return current == other.current;
		}

		bool operator!=(const Iterator& other) const {
			return current != other.current;
		}

		Iterator operator++(int) {
			Iterator tmp(*this);
			if (current != nullptr) {
				++current;
			}
			return tmp;
		}

		Iterator& operator++() {
			if (current != nullptr) {
				++current;
			}
			return *this;
		}

		Iterator operator--(int) {
			Iterator tmp(*this);
			if (current != nullptr) {
				--current;
			}
			return tmp;
		}

		Iterator& operator--() {
			if (current != nullptr) {
				--current;
			}
			return *this;
		}




	};


	TVector();
	TVector(int size);
	TVector(std::initializer_list<T> data);
	TVector(const TVector& other);
	TVector(T* data, int size);
	~TVector();


	inline T& front();
	inline T& back();
	inline const T& front() const;
	inline const T& back() const;
	inline T* data() const noexcept;
	inline int size() const noexcept;
	inline int capacity() const noexcept;

	inline T& operator[](int indx) noexcept;
	inline const T& operator[](int indx) const noexcept;
	TVector& operator=(const TVector& other);


	void print() const;

	void reset_memory(int new_size);
	void erase(int pos, int count = 1);
	void resize(int new_size);

	void push_front(T val);
	void push_back(T val);

	void insert(int pos, T val); //вставка
	void insert(T* pos, T val);

	void reserve(int capacity);

	T pop_front();
	T pop_back();


	int find_first(T val) const;
	int find_last(T val) const;
	int find_all(T val) const;


	Iterator begin() { return Iterator(_data); }
	Iterator end() { return Iterator(_data + _size); }
};


template <typename T>
TVector<T>::TVector() : _data(nullptr), _size(0), _capacity(0) {

}

template <typename T>
TVector<T>::TVector(int size) {
	_size = size;
	_capacity = find_capacity(_size);
	_data = new T[_capacity]();
}

template <typename T>
TVector<T>::TVector(std::initializer_list<T> data) {
	_size = data.size();
	_capacity = find_capacity(_size);
	_data = new T[_capacity];
	for (int i = 0; i < _size; i++) {
		_data[i] = *(data.begin() + i);
	}
}

template <typename T>
TVector<T>::TVector(const TVector& other) {
	_size = other._size;
	_capacity = other._capacity;
	_data = new T[_capacity];
	for (int i = 0; i < _size; i++) {
		_data[i] = other._data[i];
	}
}

template <typename T>
TVector<T>::TVector(T* data, int size) : _size(size), _capacity(find_capacity(size)) {
	_data = new T[_capacity];
	for (int i = 0; i < _size; i++) {
		_data[i] = data[i];
	}
}


template <typename T>
TVector<T>::~TVector() {
	if (_data != nullptr) {
		delete[] _data;
	}
}

template <typename T>
inline T& TVector<T>::front() {
	if (_size < 1) throw std::logic_error("Vector is empty");
	return _data[0];
}

template <typename T>
inline T& TVector<T>::back() {
	if (_size < 1) throw std::logic_error("Vector is empty");
	return _data[_size - 1];
}

template <typename T>
inline const T& TVector<T>::front() const {
	if (_size < 1) throw std::logic_error("Vector is empty");
	return _data[0];
}

template <typename T>
inline const T& TVector<T>::back() const {
	if (_size < 1) throw std::logic_error("Vector is empty");
	return _data[_size - 1];
}

template <typename T>
inline T* TVector<T>::data() const noexcept {
	return _data;
}

template <typename T>
inline int TVector<T>::size() const noexcept {
	return _size;
}

template <typename T>
inline int TVector<T>::capacity() const noexcept {
	return _capacity;
}

template <typename T>
inline T& TVector<T>::operator[](int indx) noexcept {
	return _data[indx];
}

template <typename T>
inline const T& TVector<T>:: operator[](int indx) const noexcept {
	return _data[indx];
}

template <typename T>
TVector<T>& TVector<T>::operator=(const TVector& other) {
	if (this != &other) {
		delete[] _data;
		_size = other._size;
		_capacity = other._capacity;
		_data = new T[_capacity];
		for (int i = 0; i < _size; i++) {
			_data[i] = other._data[i];
		}
	}

	return *this;
}

template <typename T>
void TVector<T>::print() const {
	if (_data != nullptr) {
		std::cout << "[";
		for (int i = 0; i < _size; i++) {
			if (i > 0) {
				std::cout << ", ";
			}
			std::cout << _data[i];
		}
		std::cout << "]" << std::endl;
	}
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const TVector<T>& vec) {
	os << "[";
	for (int i = 0; i < vec.size(); i++) {
		if (i > 0) os << ", ";
		os << vec[i];
	}
	os << "]";
	return os;
}

template <typename T>
void TVector<T>::reset_memory(int new_size) {
	int new_capacity = find_capacity(new_size);

	if (new_capacity != _capacity) {
		T* new_data = new T[new_capacity];

		for (int i = 0; i < new_size && i < _size; i++) {
			new_data[i] = _data[i];
		}

		delete[] _data;
		_data = new_data;
		_capacity = new_capacity;
	}
	_size = new_size;
}

template <typename T>
void TVector<T>::erase(int pos, int count) {
	if ((pos + count > _size) || (pos < 0) || (count <= 0) || (pos >= _size)) {
		throw std::logic_error("Something went wrong in erase");
	}
	for (int i = pos; i < _size - count; i++) {
		_data[i] = _data[i + count];
	}
	_size -= count;
}

template <typename T>
void TVector<T>::resize(int new_size) {
	reset_memory(new_size);
}

template <typename T>
void TVector<T>::push_back(T val) {
	if (_size != _capacity) {
		_data[_size] = val;
		++_size;
	}
	else {
		resize(_size + 1);
		_data[_size - 1] = val;
	}
}

template <typename T>
void TVector<T>::push_front(T val) {
	if (_size != _capacity) {
		for (int i = _size; i > 0; --i) {
			_data[i] = _data[i - 1];
		}
		_data[0] = val;
		++_size;
	}
	else {
		resize(_size + 1);
		for (int i = _size - 1; i > 0; --i) {
			_data[i] = _data[i - 1];
		}
		_data[0] = val;
	}
}

template <typename T>
void TVector<T>::insert(int pos, T val) {
	if ((pos < 0) || (pos > _size)) {
		throw std::logic_error("wrong position in insert");
	}

	if (_size == _capacity) {
		resize(_size + 1);
		for (int i = _size - 1; i > pos; i--) {
			_data[i] = _data[i - 1];
		}
		_data[pos] = val;
	}
	else {
		for (int i = _size; i > pos; i--) {
			_data[i] = _data[i - 1];
		}
		_data[pos] = val;
		++_size;
	}
}

template <typename T>
void TVector<T>::insert(T* pos, T val) {
	int index = pos - _data;
	insert(index, val);
}

template <typename T>
T TVector<T>::pop_front() {
	if (_size < 1) throw std::logic_error("Vecrot is empty");
	T value = _data[0];
	erase(0, 1);
	return value;
}

template <typename T>
T TVector<T>::pop_back() {
	if (_size < 1) {
		throw std::logic_error("Vector is empty");
	}
	T value = _data[_size - 1];
	--_size;
	return value;
}

template <typename T>
int TVector<T>::find_first(T val) const {
	for (int i = 0; i < _size; i++) {
		if (_data[i] == val) {
			return i;
		}
	}
	throw std::logic_error("no such number");

}

template <typename T>
int TVector<T>::find_last(T val) const {
	for (int i = _size - 1; i >= 0; --i) {
		if (_data[i] == val) {
			return i;
		}
	}
	throw std::logic_error("no such number");
}

template <typename T>
int TVector<T>::find_all(T val) const {
	int counter = 0;
	for (int i = 0; i < _size; i++) {
		if (_data[i] == val) {
			counter++;
		}
	}
	return counter;


	throw std::logic_error("no such number");
}

template <typename T>
void TVector<T>::reserve(int capacity) {
	if (capacity > _capacity) {
		int new_capacity = find_capacity(capacity);
		T* new_data = new T[new_capacity];

		for (int i = 0; i < _size; i++) {
			new_data[i] = _data[i];
		}

		delete[] _data;
		_data = new_data;
		_capacity = new_capacity;
	}
}
