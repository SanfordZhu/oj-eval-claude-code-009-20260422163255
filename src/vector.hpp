#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <climits>
#include <cstddef>

namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
public:
	class const_iterator;

	class iterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using iterator_category = std::output_iterator_tag;

	private:
		T *ptr;
		const vector *vec;

	public:
		iterator() : ptr(nullptr), vec(nullptr) {}
		iterator(T *ptr, const vector *vec) : ptr(ptr), vec(vec) {}

		iterator operator+(const int &n) const
		{
			return iterator(ptr + n, vec);
		}
		iterator operator-(const int &n) const
		{
			return iterator(ptr - n, vec);
		}
		int operator-(const iterator &rhs) const
		{
			if (vec != rhs.vec)
				throw invalid_iterator();
			return ptr - rhs.ptr;
		}
		iterator& operator+=(const int &n)
		{
			ptr += n;
			return *this;
		}
		iterator& operator-=(const int &n)
		{
			ptr -= n;
			return *this;
		}
		iterator operator++(int)
		{
			iterator tmp = *this;
			++ptr;
			return tmp;
		}
		iterator& operator++()
		{
			++ptr;
			return *this;
		}
		iterator operator--(int)
		{
			iterator tmp = *this;
			--ptr;
			return tmp;
		}
		iterator& operator--()
		{
			--ptr;
			return *this;
		}
		T& operator*() const
		{
			return *ptr;
		}
		bool operator==(const iterator &rhs) const
		{
			return ptr == rhs.ptr;
		}
		bool operator==(const const_iterator &rhs) const
		{
			return ptr == rhs.ptr;
		}
		bool operator!=(const iterator &rhs) const
		{
			return ptr != rhs.ptr;
		}
		bool operator!=(const const_iterator &rhs) const
		{
			return ptr != rhs.ptr;
		}
	};

	class const_iterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using iterator_category = std::output_iterator_tag;

	private:
		const T *ptr;
		const vector *vec;

	public:
		const_iterator() : ptr(nullptr), vec(nullptr) {}
		const_iterator(const T *ptr, const vector *vec) : ptr(ptr), vec(vec) {}
		const_iterator(const iterator &it) : ptr(&(*it)), vec(it.vec) {}

		const_iterator operator+(const int &n) const
		{
			return const_iterator(ptr + n, vec);
		}
		const_iterator operator-(const int &n) const
		{
			return const_iterator(ptr - n, vec);
		}
		int operator-(const const_iterator &rhs) const
		{
			if (vec != rhs.vec)
				throw invalid_iterator();
			return ptr - rhs.ptr;
		}
		const_iterator& operator+=(const int &n)
		{
			ptr += n;
			return *this;
		}
		const_iterator& operator-=(const int &n)
		{
			ptr -= n;
			return *this;
		}
		const_iterator operator++(int)
		{
			const_iterator tmp = *this;
			++ptr;
			return tmp;
		}
		const_iterator& operator++()
		{
			++ptr;
			return *this;
		}
		const_iterator operator--(int)
		{
			const_iterator tmp = *this;
			--ptr;
			return tmp;
		}
		const_iterator& operator--()
		{
			--ptr;
			return *this;
		}
		const T& operator*() const
		{
			return *ptr;
		}
		bool operator==(const iterator &rhs) const
		{
			return ptr == rhs.ptr;
		}
		bool operator==(const const_iterator &rhs) const
		{
			return ptr == rhs.ptr;
		}
		bool operator!=(const iterator &rhs) const
		{
			return ptr != rhs.ptr;
		}
		bool operator!=(const const_iterator &rhs) const
		{
			return ptr != rhs.ptr;
		}
	};

private:
	T *data;
	size_t sz;
	size_t cap;

	void reserve(size_t new_cap)
	{
		if (new_cap <= cap)
			return;
		T *new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));
		for (size_t i = 0; i < sz; ++i) {
			new (new_data + i) T(data[i]);
			data[i].~T();
		}
		::operator delete(data);
		data = new_data;
		cap = new_cap;
	}

public:
	vector() : data(nullptr), sz(0), cap(0) {}

	vector(const vector &other) : data(nullptr), sz(0), cap(0)
	{
		if (other.sz > 0) {
			data = static_cast<T*>(::operator new(other.sz * sizeof(T)));
			cap = other.sz;
			for (; sz < other.sz; ++sz) {
				new (data + sz) T(other.data[sz]);
			}
		}
	}

	~vector()
	{
		for (size_t i = 0; i < sz; ++i)
			data[i].~T();
		::operator delete(data);
	}

	vector &operator=(const vector &other)
	{
		if (this == &other)
			return *this;
		clear();
		if (other.sz > cap) {
			::operator delete(data);
			data = static_cast<T*>(::operator new(other.sz * sizeof(T)));
			cap = other.sz;
		}
		for (; sz < other.sz; ++sz) {
			new (data + sz) T(other.data[sz]);
		}
		return *this;
	}

	T & at(const size_t &pos)
	{
		if (pos >= sz)
			throw index_out_of_bound();
		return data[pos];
	}

	const T & at(const size_t &pos) const
	{
		if (pos >= sz)
			throw index_out_of_bound();
		return data[pos];
	}

	T & operator[](const size_t &pos)
	{
		return data[pos];
	}

	const T & operator[](const size_t &pos) const
	{
		return data[pos];
	}

	const T & front() const
	{
		if (sz == 0)
			throw container_is_empty();
		return data[0];
	}

	const T & back() const
	{
		if (sz == 0)
			throw container_is_empty();
		return data[sz - 1];
	}

	iterator begin()
	{
		return iterator(data, this);
	}

	const_iterator begin() const
	{
		return const_iterator(data, this);
	}

	const_iterator cbegin() const
	{
		return const_iterator(data, this);
	}

	iterator end()
	{
		return iterator(data + sz, this);
	}

	const_iterator end() const
	{
		return const_iterator(data + sz, this);
	}

	const_iterator cend() const
	{
		return const_iterator(data + sz, this);
	}

	bool empty() const
	{
		return sz == 0;
	}

	size_t size() const
	{
		return sz;
	}

	void clear()
	{
		for (size_t i = 0; i < sz; ++i)
			data[i].~T();
		sz = 0;
	}

	iterator insert(iterator pos, const T &value)
	{
		size_t idx = pos - begin();
		if (sz == cap) {
			size_t new_cap = cap == 0 ? 1 : cap * 2;
			T *new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));
			for (size_t i = 0; i < idx; ++i) {
				new (new_data + i) T(data[i]);
				data[i].~T();
			}
			new (new_data + idx) T(value);
			for (size_t i = idx; i < sz; ++i) {
				new (new_data + i + 1) T(data[i]);
				data[i].~T();
			}
			::operator delete(data);
			data = new_data;
			cap = new_cap;
		} else {
			for (size_t i = sz; i > idx; --i) {
				new (data + i) T(data[i - 1]);
				data[i - 1].~T();
			}
			new (data + idx) T(value);
		}
		++sz;
		return iterator(data + idx, this);
	}

	iterator insert(const size_t &ind, const T &value)
	{
		if (ind > sz)
			throw index_out_of_bound();
		return insert(begin() + ind, value);
	}

	iterator erase(iterator pos)
	{
		size_t idx = pos - begin();
		data[idx].~T();
		for (size_t i = idx + 1; i < sz; ++i) {
			new (data + i - 1) T(data[i]);
			data[i].~T();
		}
		--sz;
		return iterator(data + idx, this);
	}

	iterator erase(const size_t &ind)
	{
		if (ind >= sz)
			throw index_out_of_bound();
		return erase(begin() + ind);
	}

	void push_back(const T &value)
	{
		if (sz == cap) {
			size_t new_cap = cap == 0 ? 1 : cap * 2;
			reserve(new_cap);
		}
		new (data + sz) T(value);
		++sz;
	}

	void pop_back()
	{
		if (sz == 0)
			throw container_is_empty();
		--sz;
		data[sz].~T();
	}
};

}

#endif
