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

	void set_quit_after_first_error(const bool quit_after_first_error) noexcept
	{
		m_quit_after_first_error = quit_after_first_error;
	}

	[[nodiscard]] bool quite_after_first_error() const noexcept
	{
		return m_quit_after_first_error;
	}

private:

	Configuration() noexcept = default;

private:

	bool m_quit_after_first_error = false;
};

[[nodiscard]] inline Configuration& get_configuration() noexcept
{
	return Configuration::get_instance();
}

} // namespace tester
