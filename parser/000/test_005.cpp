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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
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

TEST_CASE("Exponentiation of literals (1)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	SUBCASE("1 ^ 2")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 3);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);

		const std::vector values{1, 2};
		CHECK_CHILDREN(exponentiation, uint64_t, values);
	}

	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	SUBCASE("1 ^ 2 ^ 3")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 5);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);

		const std::vector values{1, 2, 3};
		CHECK_CHILDREN(exponentiation, uint64_t, values);
	}

	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	SUBCASE("1 ^ 2 ^ 3 ^ 4")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 7);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);

		const std::vector values{1, 2, 3, 4};
		CHECK_CHILDREN(exponentiation, uint64_t, values);
	}

	v.add_token("^", token_type_e::Op_Circumflex, 1);

	SUBCASE("1 ^ 2 ^ 3 ^ 4 ^")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}
}

TEST_CASE("Exponentiation of literals (2)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	SUBCASE("1 ^ (2 ^ 3)")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 7);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& children = exponentiation->get_children();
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
}

TEST_CASE("Exponentiation of literals (3)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	SUBCASE("1 ^ (2 ^ (3 ^ 4)")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}

	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	SUBCASE("1 ^ (2 ^ (3 ^ 4))")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 11);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& children_great = exponentiation->get_children();
		{
			const auto& first = children_great.at(0);
			CHECK_VALUE_LITERAL_NODE(first, uint64_t, 1);
		}
		{
			const auto& child_parent_w = children_great.at(1);
			auto child_parent = DYNAMIC_CAST(
				ale::ast::ArithmeticExponentiationNode, child_parent_w
			);
			CHECK_NE(child_parent, nullptr);
			CHECK_EQ(child_parent->get_num_children(), 2);

			const auto& children_parent = child_parent->get_children();
			{
				const auto& first = children_parent.at(0);
				CHECK_VALUE_LITERAL_NODE(first, uint64_t, 2);
			}
			{
				const auto& second = children_parent.at(1);
				const std::vector values{3, 4};
				CHECK_EXPONENTIATION(second, values);
			}
		}
	}
}

TEST_CASE("Exponentiation of literals (4)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	SUBCASE("(1 ^ 2) ^ 3")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 7);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& children = exponentiation->get_children();
		{
			const auto& first = children.at(0);
			const std::vector values{1, 2};
			CHECK_EXPONENTIATION(first, values);
		}
		{
			const auto& second = children.at(1);
			CHECK_VALUE_LITERAL_NODE(second, uint64_t, 3);
		}
	}
}

TEST_CASE("Exponentiation of literals (5)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);

	SUBCASE("((1 ^ 2) ^ 3) ^ ")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}

	v.add_token("4", token_type_e::Literal_Number, 1);

	SUBCASE("((1 ^ 2) ^ 3) ^ 4")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 11);
		CHECK_EQ(
			m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto exponentiation =
			DYNAMIC_CAST(ale::ast::ArithmeticExponentiationNode, m.node);
		CHECK_NE(exponentiation, nullptr);
		CHECK_EQ(exponentiation->get_num_children(), 2);

		const auto& children_great = exponentiation->get_children();
		{
			const auto& child_parent_w = children_great.at(0);
			auto child_parent = DYNAMIC_CAST(
				ale::ast::ArithmeticExponentiationNode, child_parent_w
			);
			CHECK_NE(child_parent, nullptr);
			CHECK_EQ(child_parent->get_num_children(), 2);

			const auto& children_parent = child_parent->get_children();
			{
				const auto& child = children_parent.at(0);
				const std::vector values{1, 2};
				CHECK_EXPONENTIATION(child, values);
			}
			{
				const auto& child = children_parent.at(1);
				CHECK_VALUE_LITERAL_NODE(child, uint64_t, 3);
			}
		}
		{
			const auto& child = children_great.at(1);
			CHECK_VALUE_LITERAL_NODE(child, uint64_t, 4);
		}
	}
}

TEST_CASE("Unary +")
{
	ale::lexer::TokenVector v;
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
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
		positive->get_child()->get_node_type(),
		node_type_e::Arithmetic_Exponentiation
	);

	const auto& exponentiation = positive->get_child();
	const std::vector values{1, 2};
	CHECK_EXPONENTIATION(exponentiation, values);
}

TEST_CASE("Unary -")
{
	ale::lexer::TokenVector v;
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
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
		negative->get_child()->get_node_type(),
		node_type_e::Arithmetic_Exponentiation
	);

	const auto& exponentiation = negative->get_child();
	const std::vector values{1, 2};
	CHECK_EXPONENTIATION(exponentiation, values);
}

MAIN_TESTS
