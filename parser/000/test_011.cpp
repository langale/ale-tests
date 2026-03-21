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

#include <tests/parser/000/utils.hpp>

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

TEST_CASE("(1)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(m.node,1);
}

TEST_CASE("(1 + 2)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2};
	CHECK_ADDITION(m.node, types_uint_2, values);
}

TEST_CASE("(1 + (2 + 3))")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3};
	CHECK_ADDITION(m.node, types_uint_3, values);
}

TEST_CASE("1 + (2 + 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3};
	CHECK_ADDITION(m.node, types_uint_3, values);
}

TEST_CASE("(1 + 2) + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3};
	CHECK_ADDITION(m.node, types_uint_3, values);
}

TEST_CASE("(1 + 2) + 3 + 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4};
	CHECK_ADDITION(m.node, types_uint_4, values);
}

TEST_CASE("(1 + 2) + (3 + 4)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4};
	CHECK_ADDITION(m.node, types_uint_4, values);
}

TEST_CASE("1 + 2 + 3 + 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4};
	CHECK_ADDITION(m.node, types_uint_4, values);
}

TEST_CASE("1 + (2 + 3) + 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4};
	CHECK_ADDITION(m.node, types_uint_4, values);
}

TEST_CASE("(1 + (2 + 3) + 4)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4};
	CHECK_ADDITION(m.node, types_uint_4, values);
}

TEST_CASE("1 + (2 + 3) + 4 + (5 + 6 + 7 + 8)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("1 + (2 + 3) + 4 + (5 + 6) + (7 + 8)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("1 + (2 + 3) + 4 + ((5 + 6) + (7 + 8))")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("1 + ((2 + 3) + 4) + ((5 + 6) + (7 + 8))")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("(1 + (2 + 3) + 4) + ((5 + 6) + (7 + 8))")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("((1 + (2 + 3) + 4) + ((5 + 6) + (7 + 8)))")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7, 8};
	CHECK_ADDITION(m.node, types_uint_8, values);
}

TEST_CASE("(1 + 2) + (3 + 4 + 5) + (6 + 7)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const IntVec values{1, 2, 3, 4, 5, 6, 7};
	CHECK_ADDITION(m.node, types_uint_7, values);
}

MAIN_TESTS
