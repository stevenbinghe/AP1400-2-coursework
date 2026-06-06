#ifndef SHARED_PTR
#define SHARED_PTR

#include<iostream>
#include<utility>

template<typename T>
class SharedPtr
{
private:
	T* _p;
	size_t* p_count;
public:
	explicit SharedPtr(T* ptr)
		:_p(ptr) {
		if (ptr) {
			p_count = new size_t(1);
		}
		else {
			p_count = nullptr;
		}
	}
	SharedPtr()
		:_p(nullptr), p_count(nullptr) {
	}
	SharedPtr(SharedPtr& sptr)
		:_p(sptr._p), p_count(sptr.p_count) {
		if (p_count)
			(*p_count)++;
	}
	SharedPtr& operator=(SharedPtr& sptr)
	{
		SharedPtr p(sptr);
		std::swap(_p, p._p);
		std::swap(p_count, p.p_count);
		return *this;
	}
	~SharedPtr()
	{
		if (p_count == nullptr)
			return;
		(*p_count) -= 1;
		if (*p_count == 0)
		{
			delete _p;
			_p = nullptr;
			delete p_count;
			p_count = nullptr;
		}
		else
		{
			_p = nullptr;
			p_count = nullptr;
		}
	}
	size_t use_count() const
	{
		return p_count ? *p_count : 0;
	}
	T* get() const
	{
		return _p;
	}
	T& operator*() const
	{
		return *_p;
	}
	T* operator->() const
	{
		return _p;
	}
	void reset()
	{
		if (p_count==nullptr||--(*p_count) == 0)
		{
			delete _p;
			_p = nullptr;
			delete p_count;
			p_count = nullptr;
		}
		else
		{
			_p = nullptr;
			p_count = nullptr;
		}
	}
	void reset(T* t)
	{
		reset();
		_p = t;
		if (t) {
			p_count = new size_t(1);
		}
		else {
			p_count = nullptr;
		}
	}
	explicit operator bool() const
	{
		return _p != nullptr;
	}
};

template<typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args)
{
	return SharedPtr<T>(new T(std::forward<Args>(args)...));
}
#endif //SHARED_PTR