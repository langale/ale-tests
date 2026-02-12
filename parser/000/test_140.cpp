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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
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

TEST_CASE("1 ^ 2%3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Modulus);
	n->print_tree(std::cout);

	auto division =
		dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(std::move(n));
	CHECK_NE(division, nullptr);
	CHECK_EQ(division->get_num_children(), 2);

	auto children = division->retrieve_children();
	{
		auto first = std::move(children.at(0));
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 3);
	}
}

TEST_CASE("1 * 2 * 3/4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Modulus);

	auto division =
		dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(std::move(n));
	CHECK_NE(division, nullptr);
	CHECK_EQ(division->get_num_children(), 2);

	auto children = division->retrieve_children();
	{
		auto first = std::move(children.at(0));
		const std::vector values{1, 2, 3};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_CHILD(second, uint64_t, 4);
	}
}

TEST_CASE("1 * 2 * (3/4)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto multiplication =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	auto children = multiplication->retrieve_children();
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
		CHECK_MODULUS(third, values);
	}
}

TEST_CASE("1 * 2 * (3/4) * 5")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto multiplication =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 4);

	auto children = multiplication->retrieve_children();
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
		CHECK_MODULUS(third, values);
	}
	{
		auto fourth = std::move(children.at(3));
		CHECK_CHILD(fourth, uint64_t, 5);
	}
}

TEST_CASE("1 * (3/4) * 5 * 2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto multiplication =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 4);

	auto children = multiplication->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		const std::vector values{3, 4};
		CHECK_MODULUS(second, values);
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

TEST_CASE("1 * 3/4 * 5/2")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Modulus);

	auto division_1 =
		dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(std::move(n));
	CHECK_NE(division_1, nullptr);
	CHECK_EQ(division_1->get_num_children(), 2);

	auto children_1 = division_1->retrieve_children();
	{
		auto first_1 = std::move(children_1.at(0));
		CHECK_EQ(
			first_1->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto multiplication_2 =
			dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
				std::move(first_1)
			);
		CHECK_NE(multiplication_2, nullptr);
		CHECK_EQ(multiplication_2->get_num_children(), 2);

		auto children_2 = multiplication_2->retrieve_children();
		{
			auto first_2 = std::move(children_2.at(0));
			CHECK_EQ(first_2->get_node_type(), node_type_e::Arithmetic_Modulus);

			auto division_3 =
				dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(
					std::move(first_2)
				);
			CHECK_NE(division_3, nullptr);
			CHECK_EQ(division_3->get_num_children(), 2);

			auto children_3 = division_3->retrieve_children();
			{
				auto first_3 = std::move(children_3.at(0));
				CHECK_EQ(
					first_3->get_node_type(),
					node_type_e::Arithmetic_Exponentiation
				);

				auto multiplication_4 =
					dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
						std::move(first_3)
					);

				const std::vector values{1, 3};
				CHECK_EXPONENTIATION(multiplication_4, values);
			}
			{
				auto second_3 = std::move(children_3.at(1));
				CHECK_CHILD(second_3, uint64_t, 4);
			}
		}
		{
			auto second_2 = std::move(children_2.at(1));
			CHECK_CHILD(second_2, uint64_t, 5);
		}
	}
	{
		auto second_1 = std::move(children_1.at(1));
		CHECK_CHILD(second_1, uint64_t, 2);
	}
}

TEST_CASE("1 * (3/4) * (5/2)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto multiplication =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 3);

	auto children = multiplication->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_EQ(second->get_node_type(), node_type_e::Arithmetic_Modulus);

		auto division = dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(
			std::move(second)
		);
		const std::vector values{3, 4};
		CHECK_MODULUS(division, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_EQ(third->get_node_type(), node_type_e::Arithmetic_Modulus);

		auto division = dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(
			std::move(third)
		);
		const std::vector values{5, 2};
		CHECK_MODULUS(division, values);
	}
}

TEST_CASE("(1^3) % (4^5) % 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Modulus);

	auto division =
		dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(std::move(n));
	CHECK_NE(division, nullptr);
	CHECK_EQ(division->get_num_children(), 3);

	auto children = division->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_EQ(
			first->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto multiplication =
			dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
				std::move(first)
			);
		const std::vector values{1, 3};
		CHECK_EXPONENTIATION(multiplication, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_EQ(
			second->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);

		auto multiplication =
			dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
				std::move(second)
			);
		const std::vector values{4, 5};
		CHECK_EXPONENTIATION(multiplication, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_CHILD(third, uint64_t, 2);
	}
}

TEST_CASE("(1^3) % (4^5) * 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("%", token_type_e::Op_Percentage, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));

	auto n = std::move(m.node);
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);

	auto multiplication =
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
			std::move(n)
		);
	CHECK_NE(multiplication, nullptr);
	CHECK_EQ(multiplication->get_num_children(), 2);

	auto children_1 = multiplication->retrieve_children();
	{
		auto first_1 = std::move(children_1.at(0));
		CHECK_EQ(first_1->get_node_type(), node_type_e::Arithmetic_Modulus);

		auto division = dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(
			std::move(first_1)
		);
		CHECK_NE(division, nullptr);
		CHECK_EQ(division->get_num_children(), 2);

		auto children_2 = division->retrieve_children();
		{
			auto first = std::move(children_2.at(0));
			const std::vector values{1, 3};
			CHECK_EXPONENTIATION(first, values);
		}
		{
			auto second = std::move(children_2.at(1));
			const std::vector values{4, 5};
			CHECK_EXPONENTIATION(second, values);
		}
	}
	{
		auto second = std::move(children_1.at(1));
		CHECK_CHILD(second, uint64_t, 2);
	}
}

MAIN_TESTS
