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

#include <expected>

#include "pugixml.hpp"

#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/error_enum.hpp>
#include <ale/parser/utils/rule_enum.hpp>
#include <ale/utils/string_to_numeric.hpp>
#include <ale/parser/utils/rule_to_string.hpp>
#include <ale/parser/utils/error_to_string.hpp>

#include <tests/parser/tester_xml/src/tag_functions.hpp>
#include <tests/parser/tester_xml/src/CompareResult.hpp>

namespace tester {

#define FORMAT(...)                                                            \
	std::string                                                                \
	{                                                                          \
		std::format(__VA_ARGS__).c_str()                                       \
	}

CompareResult compare_errors(
	const ale::parser::MatchError& received_errs,
	const pugi::xml_node& node,
	const std::string_view tab
) noexcept
{
	size_t i = 0;
	for (const pugi::xml_node& child : node.children()) {

		const size_t num_errs = received_errs.errors.size();
		if (i >= num_errs) {
			return make_bad_compare_result(
				FORMAT("{}Too many errors.\n", tab) +
				FORMAT("{}    Received: {}.\n", tab, num_errs) +
				FORMAT("{}    Expected: {}.\n", tab, i + 1)
			);
		}

		const auto rec_rule =
			ale::parser::rule_to_string(received_errs.rules.at(i));
		const auto exp_rule = child.find_attribute(find_rule).as_string();
		if (exp_rule != rec_rule) {
			return make_bad_compare_result(
				FORMAT("{}In error {}, mismatch in rule.\n", tab, i) +
				FORMAT("{}    Received: '{}'.\n", tab, rec_rule) +
				FORMAT("{}    Expected: '{}'.\n", tab, exp_rule)
			);
		}

		const auto rec_type =
			ale::parser::error_to_string(received_errs.errors.at(i));
		const auto exp_type = child.find_attribute(find_type).as_string();
		if (exp_type != rec_type) {
			return make_bad_compare_result(
				FORMAT("{}In error {}, mismatch in error type.\n", tab, i) +
				FORMAT("{}    Received: '{}'.\n", tab, rec_type) +
				FORMAT("{}    Expected: '{}'.\n", tab, exp_type)
			);
		}

		const auto rec_tn =
			std::to_string(received_errs.program_token_numbers.at(i));
		const auto exp_tn = child.find_attribute(find_token_number).as_string();
		if (exp_tn != rec_tn) {
			return make_bad_compare_result(
				FORMAT(
					"{}In error {}, mismatch in program token number.\n", tab, i
				) +
				FORMAT("{}    Received: {}.\n", tab, rec_tn) +
				FORMAT("{}    Expected: {}.\n", tab, exp_tn)
			);
		}

		++i;
	}

	return make_good_compare_result(true);
}

CompareResult compare_unmatched_errors(
	const ale::parser::UnmatchedRule& received_err,
	const pugi::xml_node& node,
	const std::string_view tab
) noexcept
{
	size_t i = 0;
	for (const pugi::xml_node& child : node.children()) {

		const auto exp_rule = child.find_attribute(find_rule).as_string();
		const auto rec_rule = ale::parser::rule_to_string(received_err.rule);
		if (exp_rule != rec_rule) {
			return make_bad_compare_result(
				FORMAT("{}In error {}, mismatch in rule.\n", tab, i) +
				FORMAT("{}    Received: '{}'.\n", tab, rec_rule) +
				FORMAT("{}    Expected: '{}'.\n", tab, exp_rule)
			);
		}

		++i;
	}

	if (i > 1) {
		return make_bad_compare_result(
			FORMAT("{}Too many values in test for UnmatchedRule error.\n", tab)
		);
	}

	return make_good_compare_result(true);
}

} // namespace tester
