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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("1 ^ (a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{1ull, "a"sv};
	const StringVec types{uint_type, var_type};
	const IntVec num_children{0, 0};
	CHECK_EXPONENTIATION(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("(1 ^ a) ^ 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("(a ^ 1) ^ 2 ^ 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 3);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{"a"sv, 1ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 3);
	}
}

TEST_CASE("a ^ 1 ^ (2 ^ 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 3);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "a");
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 1);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{2ull, 3ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(third, types, vals, num_children);
	}
}

TEST_CASE("(a ^ 1 ^ 2) ^ 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{"a"sv, 1ull, 2ull};
		const StringVec types{var_type, uint_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 3);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("(a ^ 1 ^ b) ^ 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 2);
	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{"a"sv, 1ull, "b"sv};
		const StringVec types{var_type, uint_type, var_type};
		const IntVec num_children{0, 0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 3);
	}
}

TEST_CASE("a ^ (1 ^ b ^ 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, m.node);
	CHECK_EQ(exponentiation->get_num_children(), 2);
	const auto& children = exponentiation->get_children();

	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "a");
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{1ull, "b"sv, 3ull};
		const StringVec types{uint_type, var_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_EXPONENTIATION(second, types, vals, num_children);
	}
}

MAIN_TESTS
