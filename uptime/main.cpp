/*
 * uptime - a small Windows uptime utility
 * Copyright (C) https://github.com/JBlond
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <Windows.h>

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
	constexpr const char* kVersion = "uptime 1.0.0";

	struct Options
	{
		bool pretty = false;
		bool help = false;
		bool raw = false;
		bool since = false;
		bool version = false;
	};

	void PrintHelp()
	{
		std::cout
			<< "Parameter\n\n"
			<< "       -p, --pretty\n"
			<< "              show uptime in pretty format\n\n"
			<< "       -h, --help\n"
			<< "              display this help text\n\n"
			<< "       -r, --raw\n"
			<< "              Display values in a raw format. Current time and uptime are\n"
			<< "              displayed in seconds.\n\n"
			<< "       -s, --since\n"
			<< "              system up since, in yyyy-mm-dd HH:MM:SS format\n\n"
			<< "       -V, --version\n"
			<< "              display version information and exit\n";
	}

	bool ParseArgs(int argc, char* argv[], Options& options)
	{
		for (int i = 1; i < argc; ++i)
		{
			const std::string arg = argv[i];

			if (arg == "-p" || arg == "--pretty")
			{
				options.pretty = true;
			}
			else if (arg == "-h" || arg == "--help")
			{
				options.help = true;
			}
			else if (arg == "-r" || arg == "--raw")
			{
				options.raw = true;
			}
			else if (arg == "-s" || arg == "--since")
			{
				options.since = true;
			}
			else if (arg == "-V" || arg == "--version")
			{
				options.version = true;
			}
			else
			{
				std::cerr << "Unknown option: " << arg << "\n";
				return false;
			}
		}

		return true;
	}

	std::string FormatPretty(std::chrono::seconds uptime)
	{
		const auto days = std::chrono::duration_cast<std::chrono::hours>(uptime).count() / 24;
		const auto hours = (std::chrono::duration_cast<std::chrono::hours>(uptime).count()) % 24;
		const auto minutes = (std::chrono::duration_cast<std::chrono::minutes>(uptime).count()) % 60;
		const auto seconds = uptime.count() % 60;

		std::ostringstream stream;
		stream << "up ";
		bool wroteAny = false;

		if (days > 0)
		{
			stream << days << " day" << (days == 1 ? "" : "s");
			wroteAny = true;
		}
		if (hours > 0)
		{
			if (wroteAny) stream << ", ";
			stream << hours << " hour" << (hours == 1 ? "" : "s");
			wroteAny = true;
		}
		if (minutes > 0)
		{
			if (wroteAny) stream << ", ";
			stream << minutes << " minute" << (minutes == 1 ? "" : "s");
			wroteAny = true;
		}
		if (seconds > 0 || !wroteAny)
		{
			if (wroteAny) stream << ", ";
			stream << seconds << " second" << (seconds == 1 ? "" : "s");
		}

		return stream.str();
	}

	std::string FormatDefault(std::chrono::system_clock::time_point now, std::chrono::seconds uptime)
	{
		std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
		std::tm localNow{};
		localtime_s(&localNow, &nowTime);

		const auto days = std::chrono::duration_cast<std::chrono::hours>(uptime).count() / 24;
		const auto hours = (std::chrono::duration_cast<std::chrono::hours>(uptime).count()) % 24;
		const auto minutes = (std::chrono::duration_cast<std::chrono::minutes>(uptime).count()) % 60;

		std::ostringstream stream;
		stream << std::put_time(&localNow, "%H:%M:%S") << " up ";
		if (days > 0)
		{
			stream << days << " day" << (days == 1 ? "" : "s") << ", ";
		}
		stream << std::setw(2) << std::setfill('0') << hours << ':'
			   << std::setw(2) << std::setfill('0') << minutes;

		return stream.str();
	}

	std::string FormatSince(std::chrono::system_clock::time_point bootTime)
	{
		std::time_t bootTimeT = std::chrono::system_clock::to_time_t(bootTime);
		std::tm localBoot{};
		localtime_s(&localBoot, &bootTimeT);

		std::ostringstream stream;
		stream << std::put_time(&localBoot, "%Y-%m-%d %H:%M:%S");
		return stream.str();
	}
}

int main(int argc, char* argv[])
{
	Options options;
	if (!ParseArgs(argc, argv, options))
	{
		PrintHelp();
		return 1;
	}

	if (options.help)
	{
		PrintHelp();
		return 0;
	}

	if (options.version)
	{
		std::cout << kVersion << "\n";
		return 0;
	}

	const auto uptimeMs = GetTickCount64();
	const auto uptime = std::chrono::seconds(uptimeMs / 1000ULL);
	const auto now = std::chrono::system_clock::now();
	const auto bootTime = now - uptime;

	if (options.raw)
	{
		const auto nowSeconds = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();
		std::cout << nowSeconds << ' ' << uptime.count() << "\n";
		return 0;
	}

	if (options.since)
	{
		std::cout << FormatSince(bootTime) << "\n";
		return 0;
	}

	if (options.pretty)
	{
		std::cout << FormatPretty(uptime) << "\n";
		return 0;
	}

	std::cout << FormatDefault(now, uptime) << "\n";
	return 0;
}
