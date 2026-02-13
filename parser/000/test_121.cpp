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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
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

TEST_CASE("1 * 2^3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 2);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		const std::vector values{2, 3};
		CHECK_EXPONENTIATION(second, values);
	}
}

TEST_CASE("1 * 2 * 3^4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 2);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("1 * 2 * (3^4)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 2);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("1 * 2 * (3^4) * 5")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 4);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 2);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_VALUE_LITERAL_NODE(fourth, uint64_t, 5);
	}
}

TEST_CASE("1 * 2 * 3^4 * 5")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 4);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 2);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_VALUE_LITERAL_NODE(fourth, uint64_t, 5);
	}
}

TEST_CASE("1 * (3^4) * 5 * 2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 4);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_LITERAL_NODE(third, uint64_t, 5);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_VALUE_LITERAL_NODE(fourth, uint64_t, 2);
	}
}

TEST_CASE("1 * 3^4 * 5^2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{5, 2};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("1 * (3^4) * (5/2)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	const auto& children = multiplication->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
	}
	{
		const auto& second = children.at(1);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		const auto& third = children.at(2);
		const std::vector values{5, 2};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("(1*3) ^ (4*5) ^ 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto exponentiation =
		DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, n);
	CHECK_NE(exponentiation, nullptr);
	CHECK_EQ(exponentiation->get_num_children(), 3);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		const std::vector values{1, 3};
		CHECK_MULTIPLICATION(first, values);
	}
	{
		const auto& second = children.at(1);
		const std::vector values{4, 5};
		CHECK_MULTIPLICATION(second, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_LITERAL_NODE(third, uint64_t, 2);
	}
}

TEST_CASE("(1*3) ^ (4*5) * 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("*", token_type_e::Op_Asterisk, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	const auto& n = m.node;
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);

	auto multiplication =
		DYNAMIC_CAST(ale::ast::ArithmeticMultiplicationNode, n);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 2);

	const auto& children_1 = multiplication->get_children();
	{
		const auto& first_1 = children_1.at(0);
		CHECK_EQ(
			first_1->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, first_1);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& children_2 = exponentiation->get_children();
		{
			const auto& first = children_2.at(0);
			const std::vector values{1, 3};
			CHECK_MULTIPLICATION(first, values);
		}
		{
			const auto& second = children_2.at(1);
			const std::vector values{4, 5};
			CHECK_MULTIPLICATION(second, values);
		}
	}
	{
		const auto& second = children_1.at(1);
		CHECK_VALUE_LITERAL_NODE(second, uint64_t, 2);
	}
}

MAIN_TESTS
