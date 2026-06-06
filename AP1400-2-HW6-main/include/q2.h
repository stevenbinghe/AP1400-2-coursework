#ifndef Q2_H
#define Q2_H

#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<algorithm>

namespace q2
{
	struct Patient
	{
		std::string name;
		size_t age;
		size_t smokes;
		size_t area_q;
		size_t alkhol;


		size_t calsort() const { return 3 * age + 5 * smokes + 2 * area_q + 4 * alkhol; }
		bool operator<(const Patient& other) const
		{
			return this->calsort() > other.calsort();
		}
	};

	static std::vector<std::string> Splitline(const std::string& text)
	{
		size_t start = 0;
		size_t pos = 0;
		std::vector<std::string> parts;
		parts.reserve(6);
		while (pos != std::string::npos)
		{
			pos = text.find(',', start);
			std::string sub = text.substr(start, pos == std::string::npos ? std::string::npos : pos - start);
			parts.emplace_back(sub);
			start = pos + 1;
		}
		return parts;
	}

	static inline std::string trim(const std::string& s)
	{
		size_t start = 0;
		while (start < s.size() && s[start] == ' ')
			++start;
		size_t end = s.size();
		while (end > start && s[end - 1] == ' ')
			--end;
		return s.substr(start, end - start);
	}

	inline std::vector<Patient> read_file(std::string filename)
	{
		std::string line;
		std::ifstream fin(filename);
		std::vector<Patient> ps;
		if (!fin.is_open())
			return ps;
		std::getline(fin, line);
		std::getline(fin, line);
		while (std::getline(fin, line))
		{
			std::vector<std::string> parts = Splitline(line);
			if (parts.size() < 6)
				continue;
			Patient p;
			p.name = trim(parts[0]) + " " + trim(parts[1]);
			p.age = std::stoi(parts[2]);
			p.smokes = std::stoi(parts[3]);
			p.area_q = std::stoi(parts[4]);
			p.alkhol = std::stoi(parts[5]);
			ps.emplace_back(p);
		}
		return ps;
	}
	inline void sort(std::vector<Patient>& patients)
	{
		std::sort(patients.begin(), patients.end());


	}

}

#endif //Q2_H
