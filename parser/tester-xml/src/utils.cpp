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

#include <print>

#include <ale/lexer/token-vector.hpp>
#include <ale/parser/utils/parse-result.hpp>

#include "parser/tester-xml/src/utils.hpp"

namespace tester {

std::string parse_result_to_string(const ale::parser::ParseResult& res)
{
	if (ale::parser::result_is_end_of_program(res)) {
		return END_OF_PROGRAM;
	}
	if (ale::parser::result_is_match_error(res)) {
		return MATCH_ERROR;
	}
	if (ale::parser::result_is_matched_rule(res)) {
		return MATCHED_RULE;
	}
	if (ale::parser::result_is_unmatched_rule(res)) {
		return UNMATCHED_RULE;
	}
	return "??";
}

} // namespace tester
