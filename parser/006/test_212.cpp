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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("(a * 1) * b_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, "b"sv};
	const StringVec types{var_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("a * (1 * b_{2})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, "b"sv};
	const StringVec types{var_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("(b_{2} * 1) * a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"b"sv, 1ull, "a"sv};
	const StringVec types{subvar_type, uint_type, var_type};
	const IntVec num_children{1, 0, 0};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("b_{2} * (1 * a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"b"sv, 1ull, "a"sv};
	const StringVec types{subvar_type, uint_type, var_type};
	const IntVec num_children{1, 0, 0};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("(a * 1) * 2 * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, 2ull, "b"sv};
	const StringVec types{var_type, uint_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("a * (1 * 2) * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, 2ull, "b"sv};
	const StringVec types{var_type, uint_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * a * (2 * b_{3})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv, 2ull, "b"sv};
	const StringVec types{uint_type, var_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * (a * 2 * b_{3})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv, 2ull, "b"sv};
	const StringVec types{uint_type, var_type, uint_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * (2 * a * b_{3})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, 2ull, "a"sv, "b"sv};
	const StringVec types{uint_type, uint_type, var_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * (2 * a) * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, 2ull, "a"sv, "b"sv};
	const StringVec types{uint_type, uint_type, var_type, subvar_type};
	const IntVec num_children{0, 0, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("a * 1 * (b_{3} * c_{5}_{6})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, "b"sv, "c"sv};
	const StringVec types{var_type, uint_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 1, 2};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("a * (1 * b_{3}) * c_{5}_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 1ull, "b"sv, "c"sv};
	const StringVec types{var_type, uint_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 1, 2};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("(1 * a * c_{5}_{6}) * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv, "c"sv, "b"sv};
	const StringVec types{uint_type, var_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 2, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * (a * c_{5}_{6} * b_{3})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv, "c"sv, "b"sv};
	const StringVec types{uint_type, var_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 2, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("1 * (a * c_{5}_{6}) * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv, "c"sv, "b"sv};
	const StringVec types{uint_type, var_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 2, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("(1 * c_{5}_{6}) * a * b_{3}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "c"sv, "a"sv, "b"sv};
	const StringVec types{uint_type, subvar_type, var_type, subvar_type};
	const IntVec num_children{0, 2, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("(1 * c_{5}_{6}) * (a * b_{3})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "c"sv, "a"sv, "b"sv};
	const StringVec types{uint_type, subvar_type, var_type, subvar_type};
	const IntVec num_children{0, 2, 0, 1};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("(c_{5}_{6} * 2 * b_{3}) * a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"c"sv, 2ull, "b"sv, "a"sv};
	const StringVec types{subvar_type, uint_type, subvar_type, var_type};
	const IntVec num_children{2, 0, 1, 0};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

TEST_CASE("c_{5}_{6} * (2 * b_{3}) * a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"c"sv, 2ull, "b"sv, "a"sv};
	const StringVec types{subvar_type, uint_type, subvar_type, var_type};
	const IntVec num_children{2, 0, 1, 0};
	CHECK_MULTIPLICATION(m.node, types, vals, num_children);
}

MAIN_TESTS
