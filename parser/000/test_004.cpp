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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/utils/error_enum.hpp>
#include <ale/parser/utils/rule_enum.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e
#define vec std::vector

TEST_CASE("Multiplication of literals (1)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);

	SUBCASE("1 /")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}

	v.add_token("1", token_type_e::Literal_Number, 1);

	SUBCASE("1 / 1")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 3);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		const auto& division = m.node;
		const std::vector values{1, 1};
		CHECK_DIVISION(division, values);
	}

	v.add_token("/", token_type_e::Op_Slash, 1);

	SUBCASE("1 / 1 /")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}

	v.add_token("1", token_type_e::Literal_Number, 1);

	SUBCASE("1 / 1 / 1")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 5);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		const auto& division = m.node;
		const std::vector values{1, 1, 1};
		CHECK_DIVISION(division, values);
	}

	v.add_token("/", token_type_e::Op_Slash, 1);

	SUBCASE("1 / 1 / 1 /")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}

	v.add_token("4", token_type_e::Literal_Number, 1);

	SUBCASE("1 / 1 / 1 / 4")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 7);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		const auto& division = m.node;
		const std::vector values{1, 1, 1, 4};
		CHECK_DIVISION(division, values);
	}
}

TEST_CASE("Multiplication of literals (2)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	SUBCASE("1 / (2 / 3)")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 7);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		auto division = DYNAMIC_CAST(ale::ast::ArithmeticDivisionNode, m.node);
		CHECK_NE(division, nullptr);
		CHECK_EQ(division->get_num_children(), 2);

		const auto& children = division->get_children();

		{
			const auto& first = children.at(0);
			CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
		}
		{
			const auto& second = children.at(1);
			const std::vector values{2, 3};
			CHECK_DIVISION(second, values);
		}
	}

	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	SUBCASE("1 / (2 / 3) / 4")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 9);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		auto division = DYNAMIC_CAST(ale::ast::ArithmeticDivisionNode, m.node);
		CHECK_NE(division, nullptr);
		CHECK_EQ(division->get_num_children(), 3);

		const auto& children = division->get_children();

		{
			const auto& first = children.at(0);
			CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
		}
		{
			const auto& second = children.at(1);
			const std::vector values{2, 3};
			CHECK_DIVISION(second, values);
		}
		{
			const auto& third = children.at(2);
			CHECK_VALUE_LITERAL_NODE(third, uint64_t, 4);
		}
	}

	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("6", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("7", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("8", token_type_e::Literal_Number, 1);

	SUBCASE("1 / (2 / 3) / 4 / 5 / (6 / 7) / 8")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 19);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		auto division = DYNAMIC_CAST(ale::ast::ArithmeticDivisionNode, m.node);
		CHECK_NE(division, nullptr);
		CHECK_EQ(division->get_num_children(), 6);

		const auto& children = division->get_children();

		{
			const auto& first = children.at(0);
			CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
		}
		{
			const auto& second = children.at(1);
			const std::vector values{2, 3};
			CHECK_DIVISION(second, values);
		}
		{
			const auto& child = children.at(2);
			CHECK_VALUE_LITERAL_NODE(child, uint64_t, 4);
		}
		{
			const auto& child = children.at(3);
			CHECK_VALUE_LITERAL_NODE(child, uint64_t, 5);
		}
		{
			const auto& child = children.at(4);
			const std::vector values{6, 7};
			CHECK_DIVISION(child, values);
		}
		{
			const auto& child = children.at(5);
			CHECK_VALUE_LITERAL_NODE(child, uint64_t, 8);
		}
	}

	v.add_token("/", token_type_e::Op_Slash, 1);

	SUBCASE("1 / (2 / 3) / 4 / 5 / (6 / 7) / 8 /")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}

	v.add_token("(", token_type_e::Parenthesis_Left, 1);

	SUBCASE("1 / (2 / 3) / 4 / 5 / (6 / 7) / 8 / (")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Boolean_1);
	}

	v.add_token("9", token_type_e::Literal_Number, 1);

	SUBCASE("1 / (2 / 3) / 4 / 5 / (6 / 7) / 8 / (9")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}

	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("10", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	SUBCASE("1 / (2 / 3) / 4 / 5 / (6 / 7) / 8 / (9 / 10)")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 25);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);

		auto division = DYNAMIC_CAST(ale::ast::ArithmeticDivisionNode, m.node);
		CHECK_NE(division, nullptr);
		CHECK_EQ(division->get_num_children(), 7);

		const auto& children = division->get_children();

		{
			const auto& first = children.at(0);
			CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
		}
		{
			const auto& second = children.at(1);
			const std::vector values{2, 3};
			CHECK_DIVISION(second, values);
		}
		{
			const auto& third = children.at(2);
			CHECK_VALUE_LITERAL_NODE(third, uint64_t, 4);
		}
		{
			const auto& fourth = children.at(3);
			CHECK_VALUE_LITERAL_NODE(fourth, uint64_t, 5);
		}
		{
			const auto& fifth = children.at(4);
			const std::vector values{6, 7};
			CHECK_DIVISION(fifth, values);
		}
		{
			const auto& sixth = children.at(5);
			CHECK_VALUE_LITERAL_NODE(sixth, uint64_t, 8);
		}
		{
			const auto& seventh = children.at(6);
			const std::vector values{9, 10};
			CHECK_DIVISION(seventh, values);
		}
	}
}

TEST_CASE("Unary +")
{
	ale::lexer::TokenVector v;
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.next_token, 6);
	CHECK_EQ(m.node->get_node_type(), node_type_e::Positive);

	auto positive = DYNAMIC_CAST(ale::ast::PositiveNode, m.node);
	CHECK_NE(positive, nullptr);

	CHECK_EQ(
		positive->get_child()->get_node_type(), node_type_e::Arithmetic_Division
	);

	const auto& division = positive->get_child();
	const std::vector values{1, 2};
	CHECK_DIVISION(division, values);
}

TEST_CASE("Unary -")
{
	ale::lexer::TokenVector v;
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("/", token_type_e::Op_Slash, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.next_token, 6);
	CHECK_EQ(m.node->get_node_type(), node_type_e::Negative);

	auto negative = DYNAMIC_CAST(ale::ast::NegativeNode, m.node);
	CHECK_NE(negative, nullptr);

	CHECK_EQ(
		negative->get_child()->get_node_type(), node_type_e::Arithmetic_Division
	);

	const auto& division = negative->get_child();
	const std::vector values{1, 2};
	CHECK_DIVISION(division, values);
}

MAIN_TESTS
