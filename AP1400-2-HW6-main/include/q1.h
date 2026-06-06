#ifndef Q1_H
#define Q1_H

#include<iostream>

namespace q1
{
	// Non-template
	inline double gradient_descent(double init_value, double step, double(*func)(double))
	{
		double value = init_value;
		const double eps = 1e-8;
		const double gral = 1e-6;
		const size_t max_iter = 1000000;
		auto calderiv = [](double value, double eps, double(*f)(double)) {return (f(value + eps) - f(value - eps)) / (eps * 2); };

		for(size_t i = 0; i < max_iter; ++i)
		{
			double deriv = calderiv(value, eps, func);

			if (deriv < gral && deriv > -gral)
				return value;
			value = value - step * deriv;
		}
		return value;
	}

	// Template
	template<typename V, typename F>
	V gradient_descent(V init_value, V step, F func = F{})
	{
		V value = init_value;
		const double eps = 1e-8;
		const double gral = 1e-6;
		const size_t max_iter = 1000000;
		auto calderiv = [](V value, V eps, F f) {return (f(value + eps) - f(value - eps)) / (eps * 2); };

		for(size_t i = 0; i < max_iter; ++i)
		{
			V deriv = calderiv(value, eps, func);

			if (deriv < gral && deriv > -gral)
				return value;
			value = value - step * deriv;
		}
		return value;
	}

	/*
	// Original version
	template<typename F>
	double gradient_descent(double init_value, double step, F func)
	{
		double value = init_value;
		const double eps = 1e-8;
		const double gral = 1e-6;
		const size_t max_iter = 1e6;
		auto calderiv = [](double value, double eps, F func) {return (func(value + eps) - func(value - eps)) / (eps * 2); };

		for(size_t i = 0; i < max_iter; ++i)
		{
			double deriv = calderiv(value, eps, func);

			if (deriv < gral && deriv > -gral)
				return value;
			value = value - step * deriv;
		}
		return value;
	}
	*/
}


#endif //Q1_H
