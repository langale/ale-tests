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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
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

TEST_CASE("1 - 2^3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 2);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		const std::vector values{2, 3};
		CHECK_EXPONENTIATION(second, values);
	}
}

TEST_CASE("1 - 2 - 3^4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 3);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 2);
	}
	{
		auto third = std::move(children.at(2));
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("1 - 2 - (3^4)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 3);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 2);
	}
	{
		auto third = std::move(children.at(2));
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("1 - 2 - (3^4) - 5")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 4);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 2);
	}
	{
		auto third = std::move(children.at(2));
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(third, values);
	}
	{
		auto fourth = std::move(children.at(3));
		CHECK_CHILD(fourth, uint64_t, 5);
	}
}

TEST_CASE("1 - (3^4) - 5 - 2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 4);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_CHILD(third, uint64_t, 5);
	}
	{
		auto fourth = std::move(children.at(3));
		CHECK_CHILD(fourth, uint64_t, 2);
	}
}

TEST_CASE("1 - 3^4 - 5^2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 3);

	auto children = subtraction->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		const std::vector values{5, 2};
		CHECK_EXPONENTIATION(third, values);
	}
}

TEST_CASE("(1 - 3)^(4 - 5)^2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto exponentiation =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(exponentiation, nullptr);
	CHECK_EQ(exponentiation->get_num_children(), 3);

	auto children = exponentiation->retrieve_children();
	{
		auto first = std::move(children.at(0));
		const std::vector values{1, 3};
		CHECK_SUBTRACTION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		const std::vector values{4, 5};
		CHECK_SUBTRACTION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_CHILD(third, uint64_t, 2);
	}
}

TEST_CASE("(1 - 3)^(4 - 5) - 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);

	auto subtraction =
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(std::move(n));
	CHECK_NE(subtraction, nullptr);
	CHECK_EQ(subtraction->get_num_children(), 2);

	auto children = subtraction->retrieve_children();
	{
		auto parent = std::move(children.at(0));
		CHECK_EQ(
			parent->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
				std::move(parent)
			);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		auto grand_children = exponentiation->retrieve_children();
		{
			auto first = std::move(grand_children.at(0));
			const std::vector values{1, 3};
			CHECK_SUBTRACTION(first, values);
		}
		{
			auto second = std::move(grand_children.at(1));
			const std::vector values{4, 5};
			CHECK_SUBTRACTION(second, values);
		}
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 2);
	}
}

MAIN_TESTS
