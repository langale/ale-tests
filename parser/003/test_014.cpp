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

#include <ale/ast/utils/range_correctness_enum.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variable_sequence.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE("a_{1} >= ... >= a_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Greater_Equal, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Greater_Equal, 1);
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("10", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);

	auto res =
		ale::parser::parse_variable_sequence(v, 0, token_type_e::Greater_Equal);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto n = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_NE(n->get_operator(), nullptr);
	CHECK_EQ(
		n->get_operator()->get_node_type(),
		node_type_e::Comparison_Greater_Equal
	);
	CHECK_EQ(
		n->get_left_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
	CHECK_EQ(
		n->get_right_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
}

TEST_CASE("a_{1} >= ... >= b_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Greater_Equal, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Greater_Equal, 1);
	v.add_token("b", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	v.add_token("10", token_type_e::Literal_Number, 1);
	v.add_token(token_type_e::Curly_Bracket_Right, 1);

	auto res =
		ale::parser::parse_variable_sequence(v, 0, token_type_e::Greater_Equal);
	CHECK(ale::parser::result_is_match_error(res));

	const MatchError err = std::get<MatchError>(res);
	CHECK_EQ(err.errors.front(), error_e::Construction_Node_Variable_Sequence);
	CHECK_EQ(err.rules.front(), rule_e::Parse_Variable_Sequence);
	CHECK_EQ(
		err.messages.front(),
		std::format(
			"Error: '{}'.",
			ale::ast::variable_sequence_node::range_correctness_e::
				Different_Variable_Names
		)
	);
}

MAIN_TESTS
