#ifndef Q4_H
#define Q4_H

#include<iostream>
#include<vector>
#include<numeric>

namespace q4
{
	struct Vector2D
	{
		Vector2D(double x, double y)
			:x(x), y(y){ }
		double x{};
		double y{};
	};

	struct Sensor
	{
		Vector2D pos;
		double accuracy;
	};


	inline Vector2D kalman_filter(std::vector<Sensor> sensors)
	{
		double total_weight = std::accumulate(sensors.begin(), sensors.end(), 0.0, [](double sum, const Sensor& sensor) {return sum + sensor.accuracy; });
		if (total_weight == 0)
			return { 0,0 };
		double X = std::accumulate(sensors.begin(), sensors.end(), 0.0, [](double sum, const Sensor& sensor) {return sum + sensor.accuracy * sensor.pos.x; });
		double Y = std::accumulate(sensors.begin(), sensors.end(), 0.0, [](double sum, const Sensor& sensor) {return sum + sensor.accuracy * sensor.pos.y; });
		return Vector2D(X / total_weight, Y / total_weight);
	}

}


#endif //Q4_H