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

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <initializer_list>
#include <string_view>

#include <ale/lexer/lexer.hpp>

using ale::lexer::Token;
using ale::lexer::token_type_e;
using ale::lexer::TokenType;

struct ExpectedToken {
	token_type_e type;
	std::string_view text;
};

void check_tokens(
	const std::string_view input,
	const std::initializer_list<ExpectedToken> expected
)
{
	const auto read_result = ale::lexer::read_chars(std::string(input));
	REQUIRE(read_result.has_value());

	const auto tokenize_result = ale::lexer::tokenize(*read_result);
	REQUIRE(tokenize_result.has_value());

	const auto& tokens = *tokenize_result;
	REQUIRE(tokens.size() == expected.size());

	size_t i = 0;
	for (const auto& token : expected) {
		CHECK(tokens[TokenType{i}] == token.type);
		CHECK(tokens[Token{i}] == token.text);
		++i;
	}
}

TEST_CASE("Lexer tokenizes literals and identifiers")
{
	check_tokens(
		"123 45.67 \"hello world\" true false identifier _",
		{
			{token_type_e::Number, "123"},
			{token_type_e::Number, "45.67"},
			{token_type_e::String, "\"hello world\""},
			{token_type_e::True, ""},
			{token_type_e::False, ""},
			{token_type_e::Identifier, "identifier"},
			{token_type_e::Underscore, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes arithmetic operators")
{
	check_tokens(
		"+ - * / ^ %",
		{
			{token_type_e::Plus, ""},
			{token_type_e::Dash, ""},
			{token_type_e::Asterisk, ""},
			{token_type_e::Slash, ""},
			{token_type_e::Caret, ""},
			{token_type_e::Percentage, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes logical operators")
{
	check_tokens(
		"! || | && & not and or",
		{
			{token_type_e::Exclamation_Mark, ""},
			{token_type_e::Pipe2, ""},
			{token_type_e::Pipe, ""},
			{token_type_e::Ampersand2, ""},
			{token_type_e::Ampersand, ""},
			{token_type_e::Not, ""},
			{token_type_e::And, ""},
			{token_type_e::Or, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes comparisons and assignment")
{
	check_tokens(
		"== != <= < >= > =",
		{
			{token_type_e::Equal2, ""},
			{token_type_e::Not_Equal, ""},
			{token_type_e::Less_Than_Equal, ""},
			{token_type_e::Less_Than, ""},
			{token_type_e::Greater_Than_Equal, ""},
			{token_type_e::Greater_Than, ""},
			{token_type_e::Equal, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes delimiters")
{
	check_tokens(
		"( ) { } [ ] : ; , ...",
		{
			{token_type_e::Parenthesis_Left, ""},
			{token_type_e::Parenthesis_Right, ""},
			{token_type_e::Curly_Bracket_Left, ""},
			{token_type_e::Curly_Bracket_Right, ""},
			{token_type_e::Square_Bracket_Left, ""},
			{token_type_e::Square_Bracket_Right, ""},
			{token_type_e::Colon, ""},
			{token_type_e::Semicolon, ""},
			{token_type_e::Comma, ""},
			{token_type_e::Dot3, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes keywords")
{
	check_tokens(
		"let const declare if else while fn",
		{
			{token_type_e::Keyword_Let, ""},
			{token_type_e::Keyword_Const, ""},
			{token_type_e::Keyword_Declare, ""},
			{token_type_e::Keyword_If, ""},
			{token_type_e::Keyword_Else, ""},
			{token_type_e::Keyword_While, ""},
			{token_type_e::Keyword_Function, ""},
		}
	);
}

TEST_CASE("Lexer tokenizes identifiers beginning with keywords")
{
	check_tokens(
		"ifasdf whilecounting letqqqq constvalue declarethis elsewhere fnmain",
		{
			{token_type_e::Identifier, "ifasdf"},
			{token_type_e::Identifier, "whilecounting"},
			{token_type_e::Identifier, "letqqqq"},
			{token_type_e::Identifier, "constvalue"},
			{token_type_e::Identifier, "declarethis"},
			{token_type_e::Identifier, "elsewhere"},
			{token_type_e::Identifier, "fnmain"},
		}
	);
}

TEST_CASE("Lexer rejects unrecognized characters")
{
	const auto read_result = ale::lexer::read_chars("@");
	REQUIRE(read_result.has_value());
	CHECK_FALSE(ale::lexer::tokenize(*read_result).has_value());
}
