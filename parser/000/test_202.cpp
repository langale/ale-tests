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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

TEST_CASE("-2 * 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	DYNAMIC_CAST(addition, ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& addition_children = addition->get_children();
	{
		const auto& first = addition_children.at(0);
		CHECK_UNARY_NODE(first, ale::ast::NegativeNode, uint_type, 2);
	}
	{
		const auto& second = addition_children.at(1);
		CHECK_EQ(
			second->get_node_type(), node_type_e::Literal_Unsigned_Integer
		);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 6);
	}
}

TEST_CASE("-(2 * 6)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Negative);

	DYNAMIC_CAST(minus, ale::ast::NegativeNode, n);
	const auto& child = minus->get_child();

	const IntVec values{2, 6};
	CHECK_MULTIPLICATION(child, types_uint_2, values);
}

TEST_CASE("+2 * 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	DYNAMIC_CAST(addition, ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& addition_children = addition->get_children();
	{
		const auto& first = addition_children.at(0);
		CHECK_UNARY_NODE(first, ale::ast::PositiveNode, uint_type, 2);
	}
	{
		const auto& second = addition_children.at(1);
		CHECK_EQ(
			second->get_node_type(), node_type_e::Literal_Unsigned_Integer
		);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 6);
	}
}

TEST_CASE("+(2 * 6)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto& n = m.node;
	REQUIRE_EQ(n->get_node_type(), node_type_e::Positive);

	DYNAMIC_CAST(plus, ale::ast::PositiveNode, n);
	const auto& child = plus->get_child();

	const IntVec values{2, 6};
	CHECK_MULTIPLICATION(child, types_uint_2, values);
}

MAIN_TESTS
