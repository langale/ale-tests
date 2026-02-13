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

#include <tests/utils.hpp>
#include <tests/parser/000/utils.hpp>

#include <ale/detail/any_type.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e
#define vec std::vector

TEST_CASE("1 + 2 - 3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction = DYNAMIC_CAST(ale::ast::ArithmeticSubtractionNode, n);
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 2);

	const auto& children = subtraction->get_children();
	{
		const auto& first = children.at(0);
		const std::vector values{1, 2};
		CHECK_ADDITION(first, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 3);
	}
}

TEST_CASE("1 - 2 + 3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Addition);

	auto addition = DYNAMIC_CAST(ale::ast::ArithmeticAdditionNode, n);
	CHECK_NE(addition, nullptr);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);
		const std::vector values{1, 2};
		CHECK_SUBTRACTION(first, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 3);
	}
}

TEST_CASE("1 - 2 + 3 - 4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction_1 = DYNAMIC_CAST(ale::ast::ArithmeticSubtractionNode, n);
	CHECK_NE(subtraction_1, nullptr);
	CHECK_EQ(subtraction_1->get_num_children(), 2);

	const auto& subtraction_1_children = subtraction_1->get_children();
	{
		const auto& first = subtraction_1_children.at(0);
		CHECK_NE(first, nullptr);

		auto addition_2 = DYNAMIC_CAST(ale::ast::ArithmeticAdditionNode, first);
		CHECK_NE(addition_2, nullptr);
		CHECK_EQ(addition_2->get_num_children(), 2);

		const auto& addition_2_children = addition_2->get_children();
		{
			const auto& first_addition = addition_2_children.at(0);
			const std::vector values{1, 2};
			CHECK_SUBTRACTION(first_addition, values);
		}
		{
			const auto& second = addition_2_children.at(1);
			CHECK_VALUE_LITERAL_NODE(second, uint64_t, 3);
		}
	}
	{
		const auto& second = subtraction_1_children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 4);
	}
}

TEST_CASE("1 + 2 - 3 + 4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Addition);

	auto addition_1 = DYNAMIC_CAST(ale::ast::ArithmeticAdditionNode, n);
	CHECK_NE(addition_1, nullptr);
	CHECK_EQ(addition_1->get_num_children(), 2);

	const auto& addition_1_children = addition_1->get_children();
	{
		const auto& first = addition_1_children.at(0);
		CHECK_NE(first, nullptr);

		auto subtraction_2 =
			DYNAMIC_CAST(ale::ast::ArithmeticSubtractionNode, first);
		CHECK_NE(subtraction_2, nullptr);
		CHECK_EQ(subtraction_2->get_num_children(), 2);

		const auto& subtraction_2_children = subtraction_2->get_children();
		{
			const auto& first_subtraction = subtraction_2_children.at(0);
			const std::vector values{1, 2};
			CHECK_ADDITION(first_subtraction, values);
		}
		{
			const auto& second = subtraction_2_children.at(1);
			CHECK_VALUE_LITERAL_NODE(second, uint64_t, 3);
		}
	}
	{
		const auto& second = addition_1_children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 4);
	}
}

TEST_CASE("2 + - 3")
{
	ale::lexer::TokenVector v;
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Addition);

	auto addition = DYNAMIC_CAST(ale::ast::ArithmeticAdditionNode, n);
	CHECK_NE(addition, nullptr);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& addition_children = addition->get_children();
	{
		const auto& first = addition_children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 2);
	}
	{
		const auto& second = addition_children.at(1);
		CHECK_EQ(second->get_node_type(), node_type_e::Negative);

		auto negative = DYNAMIC_CAST(ale::ast::NegativeNode, second);
		CHECK_NE(negative, nullptr);

		const auto& node = negative->get_child();
		CHECK_EQ(node->get_node_type(), node_type_e::Literal);
		CHECK_VALUE_LITERAL_NODE(node, uint64_t, 3);
	}
}

MAIN_TESTS
