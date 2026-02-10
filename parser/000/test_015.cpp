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

#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e
#define vec std::vector

TEST_CASE("1 ^ 2")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const std::vector values{1, 2};
	CHECK_EXPONENTIATION(m.node, values);
}

TEST_CASE("(1 ^ 2)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const std::vector values{1, 2};
	CHECK_EXPONENTIATION(m.node, values);
}

TEST_CASE("(1 ^ 2 ^ 3)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	const std::vector values{1, 2, 3};
	CHECK_EXPONENTIATION(m.node, values);
}

TEST_CASE("(1 ^ 2) ^ 3")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 2);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		CHECK_CHILD(second, uint64_t, 3);
	}
}

TEST_CASE("1 ^ (2) ^ 3")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 3);

	const std::vector values{1, 2, 3};
	CHECK_EXPONENTIATION(n, values);
}

TEST_CASE("1 ^ (2 ^ 3)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 2);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		CHECK_CHILD(first, uint64_t, 1);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{2, 3};
		CHECK_EXPONENTIATION(second, values);
	}
}

TEST_CASE("(1 ^ 2) ^ (3 ^ 4)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 2);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{3, 4};
		CHECK_EXPONENTIATION(second, values);
	}
}

TEST_CASE("(1 ^ 2) ^ (3 ^ 4 ^ 5)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 2);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{3, 4, 5};
		CHECK_EXPONENTIATION(second, values);
	}
}

TEST_CASE("(1 ^ 2) ^ (3 ^ 4 ^ 5) ^ 6")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("6", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 3);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{3, 4, 5};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_NE(third, nullptr);
		CHECK_CHILD(third, uint64_t, 6);
	}
}

TEST_CASE("(1 ^ 2) ^ (3 ^ 4 ^ 5) ^ 6 ^ 7")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("6", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("7", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 4);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{3, 4, 5};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_NE(third, nullptr);
		CHECK_CHILD(third, uint64_t, 6);
	}
	{
		auto fourth = std::move(children.at(3));
		CHECK_NE(fourth, nullptr);
		CHECK_CHILD(fourth, uint64_t, 7);
	}
}

TEST_CASE("(1 ^ 2) ^ (3 ^ 4 ^ 5) ^ (6 ^ 7)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("5", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("6", token_type_e::Literal_Number, 1);
	v.add_token("^", token_type_e::Op_Circumflex, 1);
	v.add_token("7", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));

	auto n = dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(
		std::move(m.node)
	);

	CHECK_EQ(n->get_num_children(), 3);

	auto children = n->retrieve_children();
	{
		auto first = std::move(children.at(0));
		CHECK_NE(first, nullptr);
		const std::vector values{1, 2};
		CHECK_EXPONENTIATION(first, values);
	}
	{
		auto second = std::move(children.at(1));
		CHECK_NE(second, nullptr);
		const std::vector values{3, 4, 5};
		CHECK_EXPONENTIATION(second, values);
	}
	{
		auto third = std::move(children.at(2));
		CHECK_NE(third, nullptr);
		const std::vector values{6, 7};
		CHECK_EXPONENTIATION(third, values);
	}
}

MAIN_TESTS
