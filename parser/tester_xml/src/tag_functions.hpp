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

#include "pugixml.hpp"

namespace tester {

[[nodiscard]] inline bool
find_tag(const pugi::xml_attribute& attr, const std::string_view t)
{
	return std::string_view{attr.name()} == t;
}

[[nodiscard]] inline bool find_id(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "id");
}

[[nodiscard]] inline bool find_input(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "input");
}

[[nodiscard]] inline bool find_rule(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "rule");
}

[[nodiscard]] inline bool find_result(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "result");
}

[[nodiscard]] inline bool find_exceptions(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "exceptions");
}

[[nodiscard]] inline bool find_name(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "name");
}

[[nodiscard]] inline bool find_type(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "type");
}

[[nodiscard]] inline bool find_value(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "value");
}

[[nodiscard]] inline bool find_token_number(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "token_number");
}

[[nodiscard]] inline bool find_m_type(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_type");
}

[[nodiscard]] inline bool find_m_operator(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_operator");
}

[[nodiscard]] inline bool find_m_depth(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_depth");
}

[[nodiscard]] inline bool find_m_value(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_value");
}

[[nodiscard]] inline bool find_m_bits(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_bits");
}

[[nodiscard]] inline bool find_m_name(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_name");
}

[[nodiscard]] inline bool find_m_indices_order(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_indices_order");
}

} // namespace tester
