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

#include <iostream>
#include <print>

#include "pugixml.hpp"

#include <ale/lexer/lexer.hpp>

#include <tests/parser/tester_xml/src/utils.hpp>
#include <tests/parser/tester_xml/src/build_tree.hpp>
#include <tests/parser/tester_xml/src/tag_functions.hpp>
#include <tests/parser/tester_xml/src/compare_tree.hpp>
#include <tests/parser/tester_xml/src/compare_errors.hpp>

[[nodiscard]] std::optional<pugi::xml_document>
parse_fragment_file(const char *filename)
{
	pugi::xml_document doc;

	pugi::xml_parse_result result =
		doc.load_file(filename, pugi::parse_default | pugi::parse_fragment);

	if (!result) {
		return {};
	}

	return std::optional<pugi::xml_document>{std::in_place, std::move(doc)};
}

[[nodiscard]] std::pair<size_t, size_t>
test_file(const std::string_view file_name)
{
	std::optional<pugi::xml_document> doc_w =
		parse_fragment_file(file_name.data());

	if (not doc_w) {
		return {0, 0};
	}

	pugi::xml_document doc = std::move(*doc_w);

	size_t total_tests = 0;
	for ([[maybe_unused]] pugi::xml_node _ : doc.children()) {
		++total_tests;
	}

	size_t current_test = 0;
	size_t passed_tests = 0;
	for (pugi::xml_node node : doc.children()) {
		++current_test;

		const auto id = node.find_attribute(tester::find_id).as_string();
		const auto rule = node.find_attribute(tester::find_rule).as_string();
		const auto input = node.find_attribute(tester::find_input).as_string();
		const auto result =
			node.find_attribute(tester::find_result).as_string();

		tester::ParsingFunction func = tester::make_function(rule);

		// Reading chars

		auto read_res_w = ale::lexer::read_chars(input);
		if (not read_res_w) {
			std::println(
				"In test {}/{} ({}): Could not read chars.",
				current_test,
				total_tests,
				id
			);
			continue;
		}
		const auto chars = std::move(*read_res_w);

		// Tokenize input

		auto tokenize_res_w = ale::lexer::tokenize(chars);
		if (not tokenize_res_w) {
			std::println(
				"In test {}/{} ({}): Could not tokenize input.",
				current_test,
				total_tests,
				id
			);
			continue;
		}
		auto token_vector = std::move(*tokenize_res_w);

		// Parse input

		auto res = func(token_vector, 0);

		const auto res_str = tester::parse_result_to_string(res);
		if (res_str != result) {
			std::println(
				"In test {}/{} ({}): Results do not coincide.",
				current_test,
				total_tests,
				id
			);
			std::println("    Received: {}.", res_str);
			std::println("    Expected: {}.", result);
			continue;
		}

		if (res_str == tester::MATCHED_RULE) {
			pugi::xml_node tree_node = node.child("tree").first_child();
			const auto expected_tree = tester::construct_tree(tree_node);
			const ale::parser::MatchedRule m =
				std::move(std::get<ale::parser::MatchedRule>(res));

			if (m.next_token != token_vector.size()) {
				std::println(
					"In test {}/{} ({}): Some tokens were not consumed.",
					current_test,
					total_tests,
					id
				);
				continue;
			}

			const auto comp_res = tester::compare_trees(m.node, expected_tree);
			if (not comp_res) {
				std::println(
					"In test {}/{} ({}): Trees do not coincide.",
					current_test,
					total_tests,
					id
				);
				continue;
			}
		}
		else if (res_str == tester::MATCH_ERROR) {
			const ale::parser::MatchError errs =
				std::move(std::get<ale::parser::MatchError>(res));

			pugi::xml_node error_node = node.child("error_list");
			const auto comp_res = tester::compare_errors(errs, error_node);
			if (not comp_res) {
				std::println(
					"In test {}/{} ({}): Errors do not coincide.",
					current_test,
					total_tests,
					id
				);
				continue;
			}
		}
		else {
			std::println("Unhandled result type {}.", res_str);
			continue;
		}

		++passed_tests;
	}

	return {passed_tests, total_tests};
}

int main()
{
	std::println("Root directory: {}.", ROOT_DIRECTORY_TESTS_PARSER);
	const auto [passed, total] =
		test_file(ROOT_DIRECTORY_TESTS_PARSER "/009/test.xml");
	std::println("Results: {}/{}.", passed, total);
}
