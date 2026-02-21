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

#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variables.hpp>

TEST_CASE("a_{1)")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Parenthesis_Right, 1);

	auto res = ale::parser::parse_subscripted_variable(v, 0);
	CHECK(ale::parser::result_is_match_error(res));
	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.front(), error_e::Expected_Curly_Bracket_Right);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
}

TEST_CASE("a_{1}_{2)")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Parenthesis_Right, 1);

	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Expected_Curly_Bracket_Right);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
}

TEST_CASE("a_{1_")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Underscore, 1);

	auto res = ale::parser::parse_subscripted_variable(v, 0);
	CHECK(ale::parser::result_is_match_error(res));
	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.front(), error_e::Expected_Curly_Bracket_Right);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
}

TEST_CASE("a_{1}_{2_")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Underscore, 1);

	auto res = ale::parser::parse_subscripted_variable(v, 0);
	CHECK(ale::parser::result_is_match_error(res));
	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.front(), error_e::Expected_Curly_Bracket_Right);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
}

TEST_CASE("a_{1}_{2}_")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);

	auto res = ale::parser::parse_subscripted_variable(v, 0);
	CHECK(ale::parser::result_is_match_error(res));
	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.front(), error_e::Expected_Curly_Bracket_Left);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
}

MAIN_TESTS
