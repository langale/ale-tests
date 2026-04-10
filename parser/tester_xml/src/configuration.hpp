/*********************************************************************
 *
 * Tests for the ALE language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#pragma once

namespace tester {

class Configuration {
public:

	Configuration& operator= (const Configuration&) = delete;
	Configuration& operator= (Configuration&&) = delete;
	Configuration(const Configuration&) = delete;
	Configuration(Configuration&&) = delete;
	~Configuration() noexcept = default;

	static Configuration& get_instance() noexcept
	{
		static Configuration instance;
		return instance;
	}

	void set_verbosity(const int v) noexcept
	{
		m_verbosity = v;
	}
	[[nodiscard]] int verbosity() const noexcept
	{
		return m_verbosity;
	}

	void set_quit_after_first_error(const bool quit_after_first_error) noexcept
	{
		m_quit_after_first_error = quit_after_first_error;
	}
	[[nodiscard]] bool quit_after_first_error() const noexcept
	{
		return m_quit_after_first_error;
	}

	void set_display_errors(const bool hide) noexcept
	{
		m_display_errors = hide;
	}
	[[nodiscard]] bool display_errors() const noexcept
	{
		return m_display_errors;
	}

private:

	Configuration() noexcept = default;

public:

	static constexpr int display_full_results = 0;
	static constexpr int display_directory_progress = 1;
	static constexpr int display_directory_results = 2;
	static constexpr int display_file_progress = 3;
	static constexpr int display_file_results = 4;
	static constexpr int display_test_id_progress = 5;
	static constexpr int display_test_id_results = 6;

private:

	// quiet messages
	// 0: display full results
	// 1: display directory progress
	// 2: display directory results
	// 3: display file progress
	// 4: display file results
	// 5: display test id progress
	int m_verbosity = display_directory_progress;

	// quit program after first test/file/directory error/failure
	bool m_quit_after_first_error = false;

	// hide errors
	bool m_display_errors = false;
};

[[nodiscard]] inline Configuration& get_configuration() noexcept
{
	return Configuration::get_instance();
}

} // namespace tester
