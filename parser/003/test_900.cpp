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
#include <tests/parser/003/utils.hpp>

#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/parser/variable_sequence.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE("a_{1}, ... + a_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "1", token_type_e::Literal_Number);
	v.add_token(token_type_e::Comma, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Plus, 1);
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "10", token_type_e::Literal_Number);

	auto res = ale::parser::parse_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Plus);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Comma);
	CHECK_EQ(err.rules.at(0), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Variable_Sequence);
}

TEST_CASE("a_{1} - ... + a_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "1", token_type_e::Literal_Number);
	v.add_token(token_type_e::Dash, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Plus, 1);
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "10", token_type_e::Literal_Number);

	auto res = ale::parser::parse_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Plus);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Dash);
	CHECK_EQ(err.rules.at(0), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Variable_Sequence);
}

TEST_CASE("(a_{1}_{2} + ... + a_{3}_{4}) * ... * (a_{5}_{6} + ... - a_{7}_{8})")
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Plus,
		token_type_e::Plus,
		token_type_e::Asterisk,
		token_type_e::Asterisk,
		token_type_e::Plus,
		token_type_e::Dash
	);

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Dash);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Plus);
	CHECK_EQ(err.rules.at(0), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Variable_Sequence);
}

TEST_CASE("(a_{1}_{2} + ... + a_{3}_{4}) * ... % (a_{5}_{6} + ... - a_{7}_{8})")
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Plus,
		token_type_e::Plus,
		token_type_e::Asterisk,
		token_type_e::Percentage,
		token_type_e::Plus,
		token_type_e::Dash
	);

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Percentage);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Asterisk);
	CHECK_EQ(err.rules.at(0), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Variable_Sequence);
}

TEST_CASE("(a_{1}_{2} + ... + a_{3}_{4}) * ... % (a_{5}_{6} + ... + a_{7}_{8})")
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Plus,
		token_type_e::Plus,
		token_type_e::Asterisk,
		token_type_e::Percentage,
		token_type_e::Plus,
		token_type_e::Plus
	);

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Percentage);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Asterisk);
	CHECK_EQ(err.rules.at(0), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Variable_Sequence);
}

MAIN_TESTS
