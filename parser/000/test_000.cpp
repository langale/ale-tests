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

#define DOCTEST_CONFIG_IMPLEMENT
#include "ale/ast/zero_ary_nodes/LiteralNode.hpp"
#include "ale/detail/any_type.hpp"

#include <doctest/doctest.h>

#include <ale/parser/arithmetic_expression.hpp>

#include <tests/utils.hpp>

#define TEST_LITERAL(type, actual_value)                                       \
	auto res = ale::parser::parse_arithmetic_expression(v, 0);                 \
	CHECK(ale::parser::result_is_matched_rule(res));                           \
                                                                               \
	auto node = std::move(std::get<ale::parser::MatchedRule>(res));            \
	CHECK_NE(node.node, nullptr);                                              \
	CHECK_EQ(node.next_token, 1);                                              \
	CHECK_EQ(node.node->get_node_type(), ale::ast::node_type_t::Literal);      \
                                                                               \
	auto node_literal =                                                        \
		dynamic_unique_cast<ale::ast::LiteralNode>(std::move(node.node));      \
	CHECK_NE(node_literal, nullptr);                                           \
                                                                               \
	const auto value_optional = node_literal->get_value();                     \
	CHECK(value_optional);                                                     \
                                                                               \
	const auto& value_any = *value_optional;                                   \
	CHECK(ale::detail::is_type<type>(value_any));                              \
	CHECK_EQ(std::any_cast<type>(value_any), actual_value)

TEST_CASE("Integer literals: 1")
{
	ale::lexer::TokenVector v;
	v.add_token("1", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(uint64_t, 1);
}

TEST_CASE("Integer literals: 1234")
{
	ale::lexer::TokenVector v;
	v.add_token("1234", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(uint64_t, 1234);
}

TEST_CASE("Integer literals: -1234")
{
	ale::lexer::TokenVector v;
	v.add_token("-1234", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(int64_t, -1234);
}

TEST_CASE("Decimal literals: 0.1")
{
	ale::lexer::TokenVector v;
	v.add_token("0.1", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, 0.1);
}

TEST_CASE("Decimal literals: 0.1234")
{
	ale::lexer::TokenVector v;
	v.add_token("0.1234", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, 0.1234);
}

TEST_CASE("Decimal literals: -0.1234")
{
	ale::lexer::TokenVector v;
	v.add_token("0.1234", ale::lexer::token_type_e::Literal_Number, 1);

	TEST_LITERAL(double, -0.1234);
}

MAIN_TESTS
