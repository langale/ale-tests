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

#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

#define TEST_LITERAL(type, actual_value)                                       \
	REQUIRE(ale::parser::result_is_matched_rule(res));                           \
	auto m = std::move(std::get<MatchedRule>(res)); \
	REQUIRE_NE(m.node, nullptr);                    \
	REQUIRE_EQ(m.next_token, v.size());                     \
	CHECK_NODE_IS_LITERAL(m.node, type, actual_value);

TEST_CASE("1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	TEST_LITERAL(uint_type, 1);
}

// -----------------------------------------------------------------------------

TEST_CASE("1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	TEST_LITERAL(uint_type, 1234);
}

// -----------------------------------------------------------------------------

TEST_CASE("+1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::PositiveNode, uint_type, 1234);
}

TEST_CASE("+1235")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Plus, 1);
	v.add_token("1235", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::PositiveNode, uint_type, 1235);
}

// -----------------------------------------------------------------------------

TEST_CASE("-1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::NegativeNode, uint_type, 1234);
}

TEST_CASE("-1235")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Dash, 1);
	v.add_token("1235", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::NegativeNode, uint_type, 1235);
}

// -----------------------------------------------------------------------------

TEST_CASE("0.1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	TEST_LITERAL(double_type, 0.1);
}

// -----------------------------------------------------------------------------

TEST_CASE("0.1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	TEST_LITERAL(double_type, 0.1234);
}

// -----------------------------------------------------------------------------

TEST_CASE("+0.1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::PositiveNode, double_type, 0.1234);
}

TEST_CASE("+0.1235")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Plus, 1);
	v.add_token("0.1235", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::PositiveNode, double_type, 0.1235);
}

// -----------------------------------------------------------------------------

TEST_CASE("-0.1234")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::NegativeNode, double_type, 0.1234);
}

TEST_CASE("-0.1235")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Dash, 1);
	v.add_token("0.1235", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_arithmetic_expression(v, 0);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	CHECK_UNARY_NODE(m.node, ale::ast::NegativeNode, double_type, 0.1235);
}

// -----------------------------------------------------------------------------

MAIN_TESTS
