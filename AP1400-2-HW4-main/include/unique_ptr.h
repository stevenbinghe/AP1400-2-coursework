#ifndef UNIQUE_PTR
#define UNIQUE_PTR

#include<iostream>
#include<utility>

template<typename T>
class UniquePtr
{
private:
	T* _p;
public:
	UniquePtr()
		:_p(nullptr) {
	}
	explicit UniquePtr(T* ptr)
		:_p(ptr){ }
	~UniquePtr()
	{
		delete _p;
		_p = nullptr;
	}
	UniquePtr(const UniquePtr& ptr) = delete;

	UniquePtr& operator=(const UniquePtr& ptr) = delete;

	UniquePtr(UniquePtr&& other) noexcept : _p(other._p) {
		other._p = nullptr;
	}//move

	T* get() const
	{
		return _p;
	}

	T& operator*() const { return *_p; }
	T* operator->() const {
		return _p;
	}

	void reset()
	{
		delete _p;
		_p = nullptr;
	}
	void reset(T* t)
	{
		delete _p;
		_p = t;
	}
	T* release()
	{
		T* newptr = _p;
		_p = nullptr;
		return newptr;
	}
	explicit operator bool() const
	{
		return _p != nullptr;
	}
};

template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args)
{
	return UniquePtr<T>(new T(std::forward<Args>(args)...));
}









#endif //UNIQUE_PTR