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

#include <tests/parser/004/utils.hpp>

#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/declaration.hpp>

TEST_CASE("let a = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("let a: = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}


TEST_CASE("let a_{1} = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("let a_{1}, ..., a_{10}: = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}


TEST_CASE("const a = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("const a: = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}


TEST_CASE("const a_{1} = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("const a_{1}: = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}

TEST_CASE("const a, b_{1}, ..., b_{10}, : u64 = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}


TEST_CASE("declare a;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("declare a: ;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}


TEST_CASE("declare a_{1};")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Colon);
}

TEST_CASE("declare a_{1}: ;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}

TEST_CASE("declare a_{1}, ..., a_{10}: ;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_declaration);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));
	CHECK_EQ(err.errors.front(), error_e::Expected_Identifier);
}

MAIN_TESTS
