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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

TEST_CASE("1 - 2^3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 2);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{2, 3};
		CHECK_EXPONENTIATION(second, types_uint_2, values);
	}
}

TEST_CASE("1 - 2 - 3^4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 3);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{3, 4};
		CHECK_EXPONENTIATION(third, types_uint_2, values);
	}
}

TEST_CASE("1 - 2 - (3^4)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 3);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{3, 4};
		CHECK_EXPONENTIATION(third, types_uint_2, values);
	}
}

TEST_CASE("1 - 2 - (3^4) - 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 4);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{3, 4};
		CHECK_EXPONENTIATION(third, types_uint_2, values);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(fourth, 5);
	}
}

TEST_CASE("1 - (3^4) - 5 - 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 4);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{3, 4};
		CHECK_EXPONENTIATION(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(fourth, 2);
	}
}

TEST_CASE("1 - 3^4 - 5^2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 3);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{3, 4};
		CHECK_EXPONENTIATION(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{5, 2};
		CHECK_EXPONENTIATION(third, types_uint_2, values);
	}
}

TEST_CASE("(1 - 3)^(4 - 5)^2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, n);
	CHECK_NE(exponentiation, nullptr);
	CHECK_EQ(exponentiation->get_num_children(), 3);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{1, 3};
		CHECK_SUBTRACTION(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{4, 5};
		CHECK_SUBTRACTION(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 2);
	}
}

TEST_CASE("(1 - 3)^(4 - 5) - 2")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	DYNAMIC_CAST(subtraction, ale::ast::ArithmeticSubtractionNode, n);
	CHECK_EQ(subtraction->get_num_children(), 2);

	const auto& children = subtraction->get_children();
	{
		const auto& parent = children.at(0);
		CHECK_EQ(
			parent->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		DYNAMIC_CAST(exponentiation, ale::ast::ArithmeticExponentiationNode, parent);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& grand_children = exponentiation->get_children();
		{
			const auto& first = grand_children.at(0);
			const IntVec values{1, 3};
			CHECK_SUBTRACTION(first, types_uint_2, values);
		}
		{
			const auto& second = grand_children.at(1);
			const IntVec values{4, 5};
			CHECK_SUBTRACTION(second, types_uint_2, values);
		}
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 2);
	}
}

MAIN_TESTS
