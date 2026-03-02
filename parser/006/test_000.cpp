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

#include <tests/parser/006/utils.hpp>

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("a + 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull};
	const StringVec types{var_type, uint_type};
	const IntVec num_children{0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv};
	const StringVec types{uint_type, var_type};
	const IntVec num_children{0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv};
	const StringVec types{uint_type, var_type};
	const IntVec num_children{0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("a + 1 + 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull, 2ull};
	const StringVec types{var_type, uint_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + a + 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, 2ull};
	const StringVec types{uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("(1 + a) + 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, 2ull};
	const StringVec types{uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a + 2)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, 2ull};
	const StringVec types{uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + 2 + a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, 2ull, "a"sv};
	const StringVec types{uint_type, uint_type, var_type};
	const IntVec num_children{0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("a + 1 + 2 + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull, 2ull, 3ull};
	const StringVec types{var_type, uint_type, uint_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("(a + 1) + 2 + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull, 2ull, 3ull};
	const StringVec types{var_type, uint_type, uint_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + a + 2 + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, 2ull, 3ull};
	const StringVec types{uint_type, var_type, uint_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a + 2) + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, 2ull, 3ull};
	const StringVec types{uint_type, var_type, uint_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + 2 + a + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, 2ull, "a"sv, 3ull};
	const StringVec types{uint_type, uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + 2 + 3 + a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, 2ull, 3ull, "a"sv};
	const StringVec types{uint_type, uint_type, uint_type, var_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("a + 1 + b + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull, "b"sv, 3ull};
	const StringVec types{var_type, uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("(a + 1 + b) + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{"a"sv, 1ull, "b"sv, 3ull};
	const StringVec types{var_type, uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + a + b + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, "b"sv, 3ull};
	const StringVec types{uint_type, var_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a + b) + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "a"sv, "b"sv, 3ull};
	const StringVec types{uint_type, var_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + b + a + 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "b"sv, "a"sv, 3ull};
	const StringVec types{uint_type, var_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + b + 3 + a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const ValVec vals{1ull, "b"sv, 3ull, "a"sv};
	const StringVec types{uint_type, var_type, uint_type, var_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

MAIN_TESTS
