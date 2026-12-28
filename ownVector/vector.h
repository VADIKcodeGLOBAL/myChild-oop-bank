#pragma once

#include <iostream>
#include <stdexcept>

using namespace std;

class Viktor {
private:
	static constexpr const char* ERR_INDEX = "ice spice booty. INDEX OUT OF RANGE";
	static constexpr const char* ERR_EMPTY = "u got cyberpsychosis. VECTOR IS EMPTY";

	int size;
	int* data;
	int capacity;

	void capMULtwo() {
		if (this->capacity == 0) {
			this->capacity += 1;
		}
		else {
			this->capacity *= 2;
		}
	}

	void grow() {
		capMULtwo();
		int* newdData = new int[this->capacity];
		for (int i = 0; i < this->size; i++) {
			newdData[i] = this->data[i];
		}
		delete[] this->data;
		this->data = newdData;
	}

public:
	Viktor() {
		this->size = 0;
		this->data = nullptr;
		this->capacity = 0;
	}
	Viktor(const int size){
		if(size >= 0){
			this->size = size;
			this->data = new int[size];
			for (int i = 0; i < this->size; i++) {
				this->data[i] = 0;
			}
			this->capacity = size;
		}
		else {
			this->size = 0;
			this->capacity = 0;
			this->data = nullptr;
		}
	}

	Viktor(const Viktor& other) {
		this->size = other.size;
		this->capacity = other.capacity;
		this->data = new int[other.capacity];
		for (int i = 0; i < other.size; i++) {
			this->data[i] = other.data[i];
		}
	}

	~Viktor() {
		delete[] this->data;
	}

	//////////////////////////////////////////////////////////////

	int& operator[](int index) {
		return this->data[index];
	}

	Viktor& operator=(const Viktor& other) {
		if (this == &other) {
			return *this;
		}
		this->size = other.size;
		this->capacity = other.size;
		delete[] this->data;
		this->data = new int[other.size];
		for (int i = 0; i < other.size; i++) {
			this->data[i] = other.data[i];
		}
		return *this;
	}

	//////////////////////////////////////////////////////////////

	void pushBack(const int num) {
		if (this->size == this->capacity) {
			grow();
		}
		this->data[this->size] = num;
		this->size++;
	}

	void popBack() {
		if (isEmpty()) {
			throw out_of_range(ERR_EMPTY);
		}
		this->size--;
	}

	void pushIndex(int index, int num) {
		if (index < 0 || index > size) {
			throw out_of_range(ERR_INDEX);
		}
		if (this->size == this->capacity) {
			grow();
		}
		for (int i = this->size; i > index; i--) {
			this->data[i] = this->data[i - 1];
		}
		this->data[index] = num;
		this->size++;
	}

	void popIndex(int index) {
		if (index < 0 || index >= this->size) {
			throw out_of_range(ERR_INDEX);
		}
		for (int i = index; i < this->size - 1; i++) {
			this->data[i] = this->data[i + 1];
		}
		this->size--;
	}

	void print() const{
		for (int i = 0; i < this->size; i++) {
			cout << this->data[i] << " ";
		}
		cout << endl;
	}
	
	int getSize() const{
		return this->size;
	}

	int getCapacity() const{
		return this->capacity;
	}

	bool isEmpty() const {
		return this->size == 0;
	}

	void clear() {
		this->size = 0;
	}

	int& getFront() {
		if (isEmpty()) {
			throw out_of_range(ERR_INDEX);
		}
		return this->data[0];
	}

	int& getBack() {
		if (isEmpty()) {
			throw out_of_range(ERR_INDEX);
		}
		return this->data[this->size - 1];
	}
};