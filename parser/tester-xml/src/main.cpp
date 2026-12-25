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

#include <filesystem>
#include <algorithm>
#include <iostream>
#include <ranges>
#include <regex>
#include <print>
#include <set>

#include "pugixml.hpp"

#include <ale/lexer/lexer.hpp>
#include <ale/logger/colors.hpp>
#include <ale/ast/utils/xml-tree.hpp>
#include <ale/parser/utils/error-to-string.hpp>
#include <ale/parser/utils/rule-to-string.hpp>
#include <ale/utils/string-to-numeric.hpp>

#include "parser/tester-xml/src/utils.hpp"
#include "parser/tester-xml/src/build-tree.hpp"
#include "parser/tester-xml/src/tag-functions.hpp"
#include "parser/tester-xml/src/compare-tree.hpp"
#include "parser/tester-xml/src/compare-errors.hpp"
#include "parser/tester-xml/src/configuration.hpp"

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

void print_error_list(
	const ale::parser::MatchError& errs, const std::string_view tab
)
{
	const auto n = errs.errors.size();
	for (size_t i = 0; i < n; ++i) {
		std::println("{}{})", tab, i);
		std::println("{}    Message:      {}.", tab, errs.messages.at(i));
		std::println("{}    Error:        {}.", tab, errs.errors.at(i));
		std::println("{}    Rule:         {}.", tab, errs.rules.at(i));
		std::println(
			"{}    Token number: {}.", tab, errs.program_token_numbers.at(i)
		);
	}
}

void print_error_list(
	const ale::parser::ParseResult& res_w, const std::string_view tab
)
{
	const auto& errs = std::get<ale::parser::MatchError>(res_w);
	print_error_list(errs, tab);
}

[[nodiscard]] bool run_test(
	const std::string_view filename,
	const pugi::xml_node& test_node,
	const size_t current_test,
	const size_t total_tests
)
{
	const tester::Configuration& config = tester::get_configuration();
	static const std::string tab = "            ";

	const auto id = test_node.find_attribute(tester::find_id).as_string();
	const auto rule_str =
		test_node.find_attribute(tester::find_rule).as_string();
	const auto input = test_node.find_attribute(tester::find_input).as_string();
	const auto result =
		test_node.find_attribute(tester::find_result).as_string();
	const std::string_view exceptions_str =
		test_node.find_attribute(tester::find_exceptions).as_string();

	if (config.verbosity() >= config.display_test_id_progress) {
		std::println("{}Running test: {}.", tab, id);
	}

	bool allow_incomplete_parse = false;
	static constexpr std::string_view delim{","};
	for (const auto exception : std::views::split(exceptions_str, delim)) {
		if (std::string_view{exception} == "short_input") {
			allow_incomplete_parse = true;
		}
	}

	const auto r = ale::parser::string_to_rule(rule_str);
	if (not r.has_value()) {
		if (config.display_errors()) {
			std::println(
				COLOR(RED) "{}********************************" END_COLOR, tab
			);
			std::println("{}In file '{}'.", tab, filename);
			std::println(
				"{}In test {}/{}: {}.", tab, current_test, total_tests, id
			);
			std::println("");
			std::println("{}    Rule value '{}' is not valid.", tab, rule_str);
		}
		return false;
	}
	ale::parser::ParsingFunction func = ale::parser::make_parsing_function(*r);

	// Reading chars

	auto read_res_w = ale::lexer::read_chars(input);
	if (not read_res_w) {
		if (config.display_errors()) {
			std::println(
				COLOR(RED) "{}********************************" END_COLOR, tab
			);
			std::println("{}In file '{}'.", tab, filename);
			std::println(
				"{}In test {}/{}: {}.", tab, current_test, total_tests, id
			);
			std::println("");
			std::println("{}    Could not read chars.", tab);
		}
		return false;
	}
	const auto chars = std::move(*read_res_w);

	// Tokenize input

	auto tokenize_res_w = ale::lexer::tokenize(chars);
	if (not tokenize_res_w) {
		if (config.display_errors()) {
			std::println(
				COLOR(RED) "{}********************************" END_COLOR, tab
			);
			std::println("{}In file '{}'.", tab, filename);
			std::println(
				"{}In test {}/{} ({}).", tab, current_test, total_tests, id
			);
			std::println("");
			std::println("{}    Could not tokenize input.", tab);
			std::println("");
		}
		return false;
	}
	auto token_vector = std::move(*tokenize_res_w);

	// Parse input

	ale::parser::Parser p(token_vector);
	auto res_w = (p.*func)({});

	const auto res_str = tester::parse_result_to_string(res_w);

	if (res_str != result) {
		if (config.display_errors()) {
			std::println(
				COLOR(RED) "{}********************************" END_COLOR, tab
			);
			std::println("{}In file '{}'.", tab, filename);
			std::println(
				"{}In test {}/{} ({}).", tab, current_test, total_tests, id
			);
			std::println("");
			std::println("{}Results differ.", tab);
			std::println("{}    Received: {}.", tab, res_str);
			std::println("{}    Expected: {}.", tab, result);
			std::println("");
			std::println("{}    Input string: '{}'.", tab, input);
			std::println("");

			if (ale::parser::result_is_match_error(res_w)) {
				print_error_list(res_w, tab);
			}
		}
		return false;
	}

	if (res_str == tester::MATCHED_RULE) {
		pugi::xml_node tree_node = test_node.child("tree").first_child();
		const auto expected_tree = tester::construct_tree(tree_node);
		const ale::parser::MatchedRule m =
			std::move(std::get<ale::parser::MatchedRule>(res_w));

		const auto s = token_vector.size();
		if (not allow_incomplete_parse and m.next_token != s) {

			if (config.display_errors()) {
				std::println(
					COLOR(RED) "{}********************************" END_COLOR,
					tab
				);
				std::println("{}In file '{}'.", tab, filename);
				std::println(
					"{}In test {}/{} ({}).", tab, current_test, total_tests, id
				);
				std::println("");
				std::println("{}    Some tokens were not consumed.", tab);
				std::println("");
				std::println("{}    Input string: '{}'.", tab, input);
				std::println("");
			}
			return false;
		}

		const auto comp_res =
			tester::compare_trees(m.node, expected_tree, tab + "    ");

		if (not comp_res.has_value()) {
			if (config.display_errors()) {
				std::println(
					COLOR(RED) "{}********************************" END_COLOR,
					tab
				);
				std::println("{}In file '{}'.", tab, filename);
				std::println(
					"{}In test {}/{} ({}).", tab, current_test, total_tests, id
				);
				std::println("");
				std::println("{}    Trees differ.", tab);
				std::println("");
				std::print("{}", comp_res.error());
				std::println("");
				std::println("{}    Input string: '{}'.", tab, input);
				std::println("");
				std::println("{}    --------------", tab);
				std::println("{}    Expected tree:", tab);
				std::println("{}    --------------", tab);
				ale::ast::print_xml_tree(
					expected_tree,
					{.os = std::cout,
					 .start = tab + "    ",
					 .sep = "    ",
					 .use_tab = true,
					 .include_attributes = true}
				);
				std::println("{}    --------------", tab);
				std::println("{}    Received tree:", tab);
				std::println("{}    --------------", tab);
				ale::ast::print_xml_tree(
					m.node,
					{.os = std::cout,
					 .start = tab + "    ",
					 .sep = "    ",
					 .use_tab = true,
					 .include_attributes = true}
				);
				std::println("");
			}
			return false;
		}
	}
	else if (res_str == tester::MATCH_ERROR) {
		const ale::parser::MatchError errs =
			std::move(std::get<ale::parser::MatchError>(res_w));

		pugi::xml_node error_node = test_node.child("error_list");
		const auto comp_res =
			tester::compare_errors(errs, error_node, tab + "    ");

		if (not comp_res) {
			if (config.display_errors()) {
				std::println(
					COLOR(RED) "{}********************************" END_COLOR,
					tab
				);
				std::println("{}In file '{}'.", tab, filename);
				std::println(
					"{}In test {}/{} ({}).", tab, current_test, total_tests, id
				);
				std::println("");
				std::println("{}    Errors differ.", tab);
				std::println("");
				std::print("{}", comp_res.error());
				std::println("");
				std::println("{}    Input string: '{}'.", tab, input);
				std::println("");

				std::println("{}Errors received:", tab);
				print_error_list(errs, tab);
			}
			return false;
		}
	}
	else if (res_str == tester::UNMATCHED_RULE) {

		const ale::parser::UnmatchedRule m =
			std::get<ale::parser::UnmatchedRule>(res_w);

		pugi::xml_node error_node = test_node.child("error_list");
		const auto comp_res =
			tester::compare_unmatched_errors(m, error_node, tab + "    ");

		if (not comp_res) {

			if (config.display_errors()) {
				std::println(
					COLOR(RED) "{}********************************" END_COLOR,
					tab
				);
				std::println("{}In file '{}'.", tab, filename);
				std::println(
					"{}In test {}/{} ({}).", tab, current_test, total_tests, id
				);
				std::println("");
				std::println("{}    Errors differ.", tab);
				std::println("");
				std::print("{}", comp_res.error());
				std::println("");
			}
			return false;
		}
	}
	else {
		std::println("{}Unhandled result type {}.", tab, res_str);
		return false;
	}

	return true;
}

void display_message(
	const size_t subtotal,
	const size_t total,
	const std::string_view tab,
	const std::string_view msg
)
{
	if (total > 0) {
		const double perc =
			(static_cast<double>(subtotal) / static_cast<double>(total)) *
			100.0;

		if (subtotal == total) {
			std::println(
				COLOR(GREEN) "{}{}: {}/{} ({:.6}%)." END_COLOR,
				tab,
				msg,
				subtotal,
				total,
				perc
			);
		}
		else if (perc >= 50) {
			std::println(
				COLOR(YELLOW) "{}{}: {}/{} ({:.6}%)." END_COLOR,
				tab,
				msg,
				subtotal,
				total,
				perc
			);
		}
		else {
			std::println(
				COLOR(RED) "{}{}: {}/{} ({:.6}%)." END_COLOR,
				tab,
				msg,
				subtotal,
				total,
				perc
			);
		}
	}
	else {
		std::println("{}{}: {}/{}.", tab, msg, subtotal, total);
	}
}

[[nodiscard]] std::tuple<size_t, size_t, bool> inspect_test_file(
	const std::string_view filename, const std::string_view id_pattern
)
{
	const tester::Configuration& config = tester::get_configuration();
	static const std::string tab = "        ";

	std::regex id_regexp(std::string{id_pattern});
	try {
		id_regexp = std::regex(std::string{id_pattern});
	} catch (const std::regex_error& e) {
		std::println(
			COLOR(RED) "{}Error when creating id regular expression." END_COLOR,
			tab
		);
		std::println("{}Message: {}.", tab, e.what());
		return {0, 0, true};
	}

	std::optional<pugi::xml_document> doc_w =
		parse_fragment_file(filename.data());

	if (not doc_w) {
		std::println(
			COLOR(RED) "{}Failed to open document: {}." END_COLOR, tab, filename
		);
		return {0, 0, true};
	}

	if (config.verbosity() >= config.display_file_progress) {
		std::println(
			ITALICS(GRAY) "{}----------------------------" END_COLOR, tab
		);
		std::println("{}Run over file: '{}'.", tab, filename);
	}

	const pugi::xml_document doc = std::move(*doc_w);

	std::set<std::string> unique_ids;

	size_t total_tests = 0;
	for (pugi::xml_node node : doc.children()) {
		auto id = std::string{node.find_attribute(tester::find_id).as_string()};
		if (not std::regex_match(id, id_regexp)) {
			continue;
		}

		if (not unique_ids.contains(id)) {
			unique_ids.insert(std::move(id));
		}
		else {
			std::println("{}    Warning: id '{}' is repeated.", tab, id);
		}

		++total_tests;
	}

	size_t current_test = 0;
	size_t passed_tests = 0;
	bool should_quit_f = false;

	for (pugi::xml_node node : doc.children()) {
		const auto id = node.find_attribute(tester::find_id).as_string();
		if (not std::regex_match(id, id_regexp)) {
			continue;
		}

		const auto res = run_test(filename, node, current_test, total_tests);
		passed_tests += res;

		if (config.verbosity() >= config.display_test_id_results) {
			if (res) {
				std::println(
					"{}        Test {}: " COLOR(GREEN) "Passed" END_COLOR ".",
					tab,
					id
				);
			}
			else {
				std::println(
					"{}        Test {}: " COLOR(RED) "Failed" END_COLOR ".",
					tab,
					id
				);
			}
		}

		++current_test;

		if (config.quit_after_first_error() and not res) {
			should_quit_f = true;
			break;
		}
	}

	if (config.verbosity() >= config.display_file_results) {
		display_message(passed_tests, total_tests, tab, "File results");
	}

	return {passed_tests, total_tests, should_quit_f};
}

[[nodiscard]] std::tuple<size_t, size_t, bool, size_t, size_t>
inspect_test_directory(
	const std::string& directory_fullpath,
	const std::string_view file_pattern,
	const std::string_view id_pattern
)
{
	const tester::Configuration& config = tester::get_configuration();
	static const std::string tab = "    ";
	static const std::regex is_test_file(R"(^test-.*\.xml$)");

	std::regex file_regexp;
	try {
		file_regexp = std::regex(std::string{file_pattern});
	} catch (const std::regex_error& e) {
		std::println("{}Error when creating file regular expression.", tab);
		std::println("{}Message: {}.", tab, e.what());
		return {0, 0, true, 0, 0};
	}

	if (config.verbosity() >= config.display_directory_progress) {
		std::println(
			ITALICS(GRAY) "{}++++++++++++++++++++++++++++" END_COLOR, tab
		);
		std::println("{}Run over directory: '{}'.", tab, directory_fullpath);
	}

	std::vector<std::string> files_within_directory;

	const std::filesystem::directory_iterator directory_iterator{
		directory_fullpath
	};
	for (const std::filesystem::directory_entry& file : directory_iterator) {
		if (not file.is_regular_file()) {
			continue;
		}

		const auto filename = file.path().filename().string();
		if (not std::regex_match(filename, is_test_file)) {
			continue;
		}

		if (not std::regex_match(filename, file_regexp)) {
			continue;
		}

		files_within_directory.emplace_back(file.path().string());
	}

	std::ranges::sort(files_within_directory);

	size_t passed = 0;
	size_t total = 0;
	size_t files_inspected = 0;
	bool should_quit_d = false;

	for (const std::string& file : files_within_directory) {
		const auto [passed_file, total_file, should_quit_f] =
			inspect_test_file(file, id_pattern);

		passed += passed_file;
		total += total_file;
		files_inspected += (passed_file == total_file);

		if (should_quit_f) {
			should_quit_d = true;
			break;
		}
	}

	if (config.verbosity() >= config.display_directory_results) {
		display_message(passed, total, tab, "Tests");

		const size_t total_files = files_within_directory.size();
		display_message(files_inspected, total_files, tab, "Files");
	}

	return {
		passed,
		total,
		should_quit_d,
		files_inspected,
		files_within_directory.size()
	};
}

void inspect_root_directory(
	const std::string_view directory_pattern,
	const std::string_view file_pattern,
	const std::string_view id_pattern
)
{
	const tester::Configuration& config = tester::get_configuration();
	static const std::string tab = "";
	static const std::regex is_test_dir(R"([0-9][0-9][0-9])");

	std::regex dir_regexp;
	try {
		dir_regexp = std::regex(std::string{directory_pattern});
	} catch (const std::regex_error& e) {
		std::println(
			"{}Error when creating directory regular expression.", tab
		);
		std::println("{}Message: {}.", tab, e.what());
		return;
	}

	std::println(ITALICS(GRAY) "============================" END_COLOR);
	std::println(
		"Inspect directories within base root path: '{}'.",
		ALE_PARSER_XML_TESTS_ROOT_DIRECTORY
	);

	std::vector<std::string> test_directories;

	std::filesystem::directory_iterator dir_iter(
		ALE_PARSER_XML_TESTS_ROOT_DIRECTORY
	);
	for (const std::filesystem::directory_entry& dir : dir_iter) {
		if (not dir.is_directory()) {
			continue;
		}

		const auto dirname = dir.path().filename().string();
		if (not std::regex_match(dirname, is_test_dir)) {
			continue;
		}
		if (not std::regex_match(dirname, dir_regexp)) {
			continue;
		}

		test_directories.emplace_back(dir.path().string());
	}

	std::ranges::sort(test_directories);

	size_t passed = 0;
	size_t total = 0;
	size_t files_inspected = 0;
	size_t total_files = 0;

	for (const std::string& directory : test_directories) {

		const auto
			[passed_dir,
			 total_dir,
			 should_quit_d,
			 files_inspected_d,
			 total_files_d] =
				inspect_test_directory(directory, file_pattern, id_pattern);

		passed += passed_dir;
		total += total_dir;
		files_inspected += files_inspected_d;
		total_files += total_files_d;

		if (should_quit_d) {
			break;
		}
	}

	if (config.verbosity() >= config.display_full_results) {
		std::println(ITALICS(GRAY) "============================" END_COLOR);
		display_message(passed, total, tab, "Tests");
		display_message(files_inspected, total_files, tab, "Files");
	}
}

int main(int argc, char *argv[])
{
	std::println("Root directory: '{}'.", ALE_PARSER_XML_TESTS_ROOT_DIRECTORY);

	tester::Configuration& config = tester::get_configuration();

	std::string_view directory_pattern = ".*";
	std::string_view file_pattern = ".*";
	std::string_view id_pattern = ".*";

	for (int i = 1; i < argc; ++i) {
		const std::string_view option{argv[i]};
		if (option == "--directory" or option == "-d") {
			directory_pattern = argv[i + 1];
			++i;
		}
		else if (option == "--file" or option == "-f") {
			file_pattern = argv[i + 1];
			++i;
		}
		else if (option == "--id") {
			id_pattern = argv[i + 1];
			++i;
		}
		else if (option == "--show-errors" or option == "-e") {
			config.set_display_errors(true);
		}
		else if (option == "--quit-after-fail" or
				 option == "--quit-after-first-fail") {

			config.set_quit_after_first_error(true);
		}
		else if (option == "--verbosity" or option == "-v") {
			std::string_view value{argv[i + 1]};

			std::optional<int> v = ale::utils::parse_value<int>(value);
			if (not v.has_value()) {
				std::println("Error");
				std::println("    Value for verbosity parameter '{}'", value);
				std::println("    could not be converted to int.");
				return 1;
			}
			config.set_verbosity(*v);
			++i;
		}
		else {
			std::println("Unhandled option '{}'.", option);
		}
	}

	std::println("Find within directory: '{}'.", directory_pattern);
	std::println("Find within file:      '{}'.", file_pattern);
	std::println("Find within id:        '{}'.", id_pattern);
	std::println("verbosity level:       '{}'.", config.verbosity());

	inspect_root_directory(directory_pattern, file_pattern, id_pattern);
}
