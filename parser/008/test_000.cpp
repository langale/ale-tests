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

#include <tests/parser/008/utils.hpp>

#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("a_{1} < ... < b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Comparison_Less_Than, false
	);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

TEST_CASE("a_{1} <= ... <= b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Comparison_Less_Equal, false
	);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

TEST_CASE("a_{1} > ... > b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Than, false
	);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

TEST_CASE("a_{1} >= ... >= b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Equal, false
	);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

TEST_CASE("a_{1} == ... == b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq =
		make_varseq("a", {2}, "b", {3}, node_type_e::Comparison_Equal, false);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

TEST_CASE("a_{1} != ... != b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Comparison_Not_Equal, false
	);
	CHECK_VARIABLE_SEQUENCE_NODE_1(m.node, varseq);
}

MAIN_TESTS
