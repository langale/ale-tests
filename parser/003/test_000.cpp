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
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variable_sequence.hpp>

TEST_CASE("a_{1}, ..., a_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "1", token_type_e::Literal_Number);
	v.add_token(token_type_e::Comma, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Comma, 1);
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "10", token_type_e::Literal_Number);

	auto res = ale::parser::parse_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	DYNAMIC_CAST(n, ale::ast::VariableSequenceNode, m.node);

	CHECK_NE(n->get_operator(), nullptr);
	DYNAMIC_CAST(op, ale::ast::CommaSeparatedGroupNode, n->get_operator());
	CHECK_EQ(op->get_node_type(), node_type_e::Comma_Separated_Group);

	CHECK_EQ(
		n->get_left_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
	DYNAMIC_CAST(left, ale::ast::SubscriptedVariableNode, n->get_left_child());
	CHECK_EQ(left->get_variable_name(), "a");

	CHECK_EQ(
		n->get_right_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
	DYNAMIC_CAST(
		right, ale::ast::SubscriptedVariableNode, n->get_right_child()
	);
	CHECK_EQ(right->get_variable_name(), "a");
}

TEST_CASE("a_{1}, ..., b_{10}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	add_subscript(v, "1", token_type_e::Literal_Number);
	v.add_token(token_type_e::Comma, 1);
	v.add_token(token_type_e::Dotdotdot, 1);
	v.add_token(token_type_e::Comma, 1);
	v.add_token("b", token_type_e::Identifier, 1);
	add_subscript(v, "10", token_type_e::Literal_Number);

	auto res = ale::parser::parse_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	DYNAMIC_CAST(n, ale::ast::VariableSequenceNode, m.node);

	CHECK_NE(n->get_operator(), nullptr);
	DYNAMIC_CAST(op, ale::ast::CommaSeparatedGroupNode, n->get_operator());
	CHECK_EQ(op->get_node_type(), node_type_e::Comma_Separated_Group);

	CHECK_EQ(
		n->get_left_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
	DYNAMIC_CAST(left, ale::ast::SubscriptedVariableNode, n->get_left_child());
	CHECK_EQ(left->get_variable_name(), "a");

	CHECK_EQ(
		n->get_right_child()->get_node_type(), node_type_e::Subscripted_Variable
	);
	DYNAMIC_CAST(
		right, ale::ast::SubscriptedVariableNode, n->get_right_child()
	);
	CHECK_EQ(right->get_variable_name(), "b");
}

MAIN_TESTS
