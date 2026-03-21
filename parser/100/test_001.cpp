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

TEST_CASE("{ let a: u32 = 1; a = 4; }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	constexpr TypesArray ts{
		node_type_e::Declaration_Let, node_type_e::Assignation
	};
	CHECK_TYPES_INSTRUCTION_BLOCK_NODE(m.node, ts);
}

TEST_CASE("{ let a: u32 = 1; a = 5; let b: u32 = 2; b = 3; }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	constexpr TypesArray ts{
		node_type_e::Declaration_Let,
		node_type_e::Assignation,
		node_type_e::Declaration_Let,
		node_type_e::Assignation
	};
	CHECK_TYPES_INSTRUCTION_BLOCK_NODE(m.node, ts);
}

TEST_CASE("{ let a: u32 = 1; b = 5; let b: u32 = 2; a = 3; }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	constexpr TypesArray ts{
		node_type_e::Declaration_Let,
		node_type_e::Assignation,
		node_type_e::Declaration_Let,
		node_type_e::Assignation
	};
	CHECK_TYPES_INSTRUCTION_BLOCK_NODE(m.node, ts);
}

TEST_CASE("{ let a: u32 = 1; let b: u32 = 2; a = 3; b = 5; }")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_instruction_block);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	constexpr TypesArray ts{
		node_type_e::Declaration_Let,
		node_type_e::Declaration_Let,
		node_type_e::Assignation,
		node_type_e::Assignation
	};
	CHECK_TYPES_INSTRUCTION_BLOCK_NODE(m.node, ts);
}

MAIN_TESTS
