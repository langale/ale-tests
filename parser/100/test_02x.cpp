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

#include <tests/parser/100/utils.hpp>

#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/parser/instruction_block.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("{ declare a: u32;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));

	CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Instruction_Block);
}

TEST_CASE("{ declare a: u32; a = 1 }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));

	CHECK_EQ(err.errors.front(), error_e::Expected_Semicolon);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Assignation);
}

TEST_CASE("{ declare a: u32; a = ; }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_match_error(res));

	auto err = std::move(std::get<MatchError>(res));

	CHECK_EQ(err.errors.at(0), error_e::Unexpected_Semicolon);
	CHECK_EQ(err.errors.at(1), error_e::Expected_Expression_Arithmetic);

	CHECK_EQ(err.rules.at(0), rule_e::Parse_Expression_Arithmetic_4);
	CHECK_EQ(err.rules.at(1), rule_e::Parse_Expression_Arithmetic_3);
}

MAIN_TESTS
