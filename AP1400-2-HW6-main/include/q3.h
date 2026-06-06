#ifndef Q3_H
#define Q3_H

#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<algorithm>
#include<queue>

namespace q3
{

	struct Flight
	{
		std::string flight_number;
		size_t duration;
		size_t connections;
		size_t connection_times;
		size_t price;

		size_t calqueue() const
		{
			return duration + connection_times + 3 * price;
		}
		bool operator<(const Flight& other) const
		{
			return this->calqueue() > other.calqueue();
		}
	};

	static std::vector<std::string> Splitline(const std::string& text, const std::string lim)
	{
		if (lim.empty())
			return { text };
		size_t start = 0;
		size_t pos = 0;
		std::vector<std::string> parts;
		while (pos != std::string::npos)
		{
			pos = text.find(lim, start);
			std::string sub = text.substr(start, pos == std::string::npos ? std::string::npos : pos - start);
			parts.emplace_back(sub);
			start = pos + lim.size();
		}
		return parts;
	}

	static size_t time(const std::string text)
	{
		std::vector<std::string> hour = Splitline(text, "h");
		size_t time = std::stoul(hour[0])*60;
		if (hour.size() > 1 && !hour[1].empty())
		{
			std::vector<std::string> min = Splitline(hour[1], "m");
			time += std::stoul(min[0]);
		}
		return time;

	}

	inline std::priority_queue<Flight> gather_flights(const std::string filename)
	{
		std::ifstream fin(filename);
		if (!fin.is_open())
			return {};
		std::priority_queue<Flight> flights;
		std::string line;
		while (std::getline(fin, line))
		{
			std::vector<std::string> rough = Splitline(line, " - ");
			std::vector<std::string> flightnum = Splitline(rough[0], ":");
			std::vector<std::string> flightdur = Splitline(rough[1], ":");
			std::vector<std::string> flightcon = Splitline(rough[2], ":");
			std::vector<std::string> flightcontime = Splitline(rough[3], ":");
			std::vector<std::string> flightprice = Splitline(rough[4], ":");
			std::vector<std::string> flighttimes = Splitline(flightcontime[1], ",");

			Flight flight;
			flight.flight_number = flightnum[1];
			flight.duration = time(flightdur[1]);
			flight.connections = std::stoul(flightcon[1]);
			size_t contimes = 0;
			for (auto& i : flighttimes)
			{
				contimes += time(i);
			}
			flight.connection_times = contimes;
			flight.price = std::stoul(flightprice[1]);

			flights.push(flight);
			
		}
		return flights;
	}

}

#endif //Q3_H