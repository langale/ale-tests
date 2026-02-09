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
#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e
#define vec std::vector

#define TEST_LITERAL(type, actual_value)                                       \
	auto res = ale::parser::parse_arithmetic_expression(v, 0);                 \
	CHECK(ale::parser::result_is_matched_rule(res));                           \
                                                                               \
	auto m = std::move(std::get<MatchedRule>(res));                            \
	CHECK_NE(m.node, nullptr);                                                 \
	CHECK_EQ(m.next_token, 1);                                                 \
	CHECK_EQ(m.node->get_node_type(), node_type_e::Literal);                   \
                                                                               \
	CHECK_CHILD(m.node, type, actual_value)

#define CHECK_UNARY_NODE(node_type, type, actual_value)                        \
	auto res = ale::parser::parse_arithmetic_expression(v, 0);                 \
	CHECK(ale::parser::result_is_matched_rule(res));                           \
                                                                               \
	auto m = std::move(std::get<MatchedRule>(res));                            \
	CHECK_NE(m.node, nullptr);                                                 \
	CHECK_EQ(m.next_token, 2);                                                 \
                                                                               \
	auto unary = dynamic_unique_cast<node_type>(std::move(m.node));            \
	CHECK_NE(unary, nullptr);                                                  \
                                                                               \
	auto literal_node = unary->retrieve_child();                               \
	CHECK_CHILD(literal_node, type, actual_value);

TEST_CASE("Integer: 1")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);

	TEST_LITERAL(uint64_t, 1);
}

TEST_CASE("Integer: 1234")
{
	ale::lexer::TokenVector v;
	v.add_token("1234", token_type_e::Literal_Number, 1);

	TEST_LITERAL(uint64_t, 1234);
}

TEST_CASE("Integer: -1234")
{
	ale::lexer::TokenVector v;
	v.add_token("-1234", token_type_e::Literal_Number, 1);

	TEST_LITERAL(int64_t, -1234);
}

TEST_CASE("Decimal: 0.1")
{
	ale::lexer::TokenVector v;
	v.add_token("0.1", token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, 0.1);
}

TEST_CASE("Decimal: 0.1234")
{
	ale::lexer::TokenVector v;
	v.add_token("0.1234", token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, 0.1234);
}

TEST_CASE("Decimal: -0.1234")
{
	ale::lexer::TokenVector v;
	v.add_token("-0.1234", token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, -0.1234);
}

TEST_CASE("Integer: unary +")
{
	ale::lexer::TokenVector v;
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("1234", token_type_e::Literal_Number, 1);

	CHECK_UNARY_NODE(ale::ast::PositiveNode, uint64_t, 1234);
}

TEST_CASE("Integer: unary -")
{
	ale::lexer::TokenVector v;
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("1234", token_type_e::Literal_Number, 1);

	CHECK_UNARY_NODE(ale::ast::NegativeNode, uint64_t, 1234);
}

TEST_CASE("Decimal: unary +")
{
	ale::lexer::TokenVector v;
	v.add_token("+", token_type_e::Op_Plus, 1);
	v.add_token("0.1234", token_type_e::Literal_Number, 1);

	CHECK_UNARY_NODE(ale::ast::PositiveNode, double, 0.1234);
}

TEST_CASE("Decimal: unary -")
{
	ale::lexer::TokenVector v;
	v.add_token("-", token_type_e::Op_Minus, 1);
	v.add_token("0.1234", token_type_e::Literal_Number, 1);

	CHECK_UNARY_NODE(ale::ast::NegativeNode, double, 0.1234);
}

MAIN_TESTS
