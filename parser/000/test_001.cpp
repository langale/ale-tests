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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/utils/error_enum.hpp>
#include <ale/parser/utils/rule_enum.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e
#define vec std::vector

TEST_CASE("Addition of literals (1)")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token("+", token_type_e::Op_Plus, 1);

	SUBCASE("1+")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));

		const MatchError err = std::get<MatchError>(res);
		const auto errs = vec{error_e::Unexpected_End_Of_Program,
				error_e::Expected_Expression_Arithmetic};

		CHECK_EQ(
			err.errors,
			vec{error_e::Unexpected_End_Of_Program,
				error_e::Expected_Expression_Arithmetic}
		);
		CHECK_EQ(
			err.rules,
			vec{rule_e::Parse_Expression_Arithmetic,
				rule_e::Parse_Expression_Arithmetic}
		);
		CHECK_EQ(err.program_token_numbers, std::vector{0ul, 1ul});
	}

	v.add_token("1", token_type_e::Literal_Number, 1);

	SUBCASE("1+1")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 3);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);

		auto summation = dynamic_unique_cast<ale::ast::ArithmeticAdditionNode>(
			std::move(m.node)
		);
		CHECK_EQ(summation->get_num_children(), 2);
	}

	v.add_token("+", token_type_e::Op_Plus, 1);

	SUBCASE("1+1+")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_match_error(res));

		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(
			err.errors,
			vec{error_e::Unexpected_End_Of_Program,
				error_e::Expected_Expression_Arithmetic,
				error_e::Expected_Expression_Arithmetic}
		);
		CHECK_EQ(
			err.rules,
			vec{rule_e::Parse_Expression_Arithmetic,
				rule_e::Parse_Expression_Arithmetic,
				rule_e::Parse_Expression_Arithmetic}
		);
		CHECK_EQ(err.program_token_numbers, std::vector{0ul, 1ul, 2ul, 3ul});
	}

	v.add_token("1", token_type_e::Literal_Number, 1);

	SUBCASE("1+1+1")
	{
		auto res = ale::parser::parse_arithmetic_expression(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.next_token, 6);
		CHECK_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);

		auto summation = dynamic_unique_cast<ale::ast::ArithmeticAdditionNode>(
			std::move(m.node)
		);
		CHECK_EQ(summation->get_num_children(), 3);
	}
}

MAIN_TESTS
