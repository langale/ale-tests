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

#include <format>

#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/ParseParams.hpp>
#include <ale/parser/Parser.hpp>

namespace tester {

using ParsingFunction =
	ale::parser::ParseResult (ale::parser::Parser::*)(ale::parser::ParseParams);

[[nodiscard]] ParsingFunction make_function(const std::string_view s);

static constexpr auto MATCHED_RULE = "MatchedRule";
static constexpr auto MATCH_ERROR = "MatchError";
static constexpr auto END_OF_PROGRAM = "EndOfProgram";
static constexpr auto UNMATCHED_RULE = "UnmatchedRule";

[[nodiscard]] std::string
parse_result_to_string(const ale::parser::ParseResult& res);

} // namespace tester

template <>
struct std::formatter<std::vector<size_t>> : std::formatter<std::string> {
	auto format(const std::vector<size_t>& v, std::format_context& ctx) const
	{
		auto out = ctx.out();
		out = std::format_to(out, "[");
		if (v.size() > 0) {
			out = std::format_to(out, "{}", v[0]);
			for (size_t i = 1; i < v.size(); ++i) {
				out = std::format_to(out, ", {}", v[i]);
			}
		}
		out = std::format_to(out, "]");
		return out;
	}
};
