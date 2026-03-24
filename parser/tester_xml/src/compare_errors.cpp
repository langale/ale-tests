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

#include "pugixml.hpp"

#if defined DEBUG
#include <cassert>
#endif
#include <print>

#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/error_enum.hpp>
#include <ale/parser/utils/rule_enum.hpp>
#include <ale/utils/string_to_numeric.hpp>

#include <tests/parser/tester_xml/src/tag_functions.hpp>

namespace tester {

[[nodiscard]] static bool find_token_number(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "token_number");
}

[[nodiscard]] bool compare_errors(
	const ale::parser::MatchError& received_errs, const pugi::xml_node& node
) noexcept
{
	size_t i = 0;
	for (const pugi::xml_node& child : node.children()) {
#if defined DEBUG
		assert(i < received_errs.errors.size());
		assert(i < received_errs.rules.size());
		assert(i < received_errs.program_token_numbers.size());
#endif

		const auto exp_rule = *ale::parser::string_to_rule(
			child.find_attribute(find_rule).as_string()
		);
		const auto rec_rule = received_errs.rules[i];
		if (exp_rule != rec_rule) {
			std::println("In error {}, mismatch in rule.", i);
			std::println("    Received: {}.", rec_rule);
			std::println("    Expected: {}.", exp_rule);
			return false;
		}

		const auto exp_type = *ale::parser::string_to_error(
			child.find_attribute(find_type).as_string()
		);
		const auto rec_type = received_errs.errors[i];
		if (exp_type != rec_type) {
			std::println("In error {}, mismatch in error type.", i);
			std::println("    Received: {}.", rec_type);
			std::println("    Expected: {}.", exp_type);
			return false;
		}

		const auto exp_tn = *ale::utils::parse_value<size_t>(
			child.find_attribute(find_token_number).as_string()
		);
		const auto rec_tn = received_errs.program_token_numbers[i];
		if (exp_tn != rec_tn) {
			std::println("In error {}, mismatch in program token number.", i);
			std::println("    Received: {}.", rec_tn);
			std::println("    Expected: {}.", exp_tn);
			return false;
		}

		++i;
	}

	return true;
}

} // namespace tester
