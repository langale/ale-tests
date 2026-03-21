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

#include <tests/parser/005/utils.hpp>

#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/assignation.hpp>

TEST_CASE("a_{1}, ..., a_{10} = 1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_assignation);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Assignation);

	DYNAMIC_CAST(n, ale::ast::AssignationNode, m.node);

	{
		const auto& left = n->get_left_child();
		REQUIRE_NE(left, nullptr);
		REQUIRE_EQ(left->get_node_type(), node_type_e::Sequence);

		DYNAMIC_CAST(variables, ale::ast::SequenceNode, left);
		CHECK(variables->get_operator_type().has_value());
		CHECK_EQ(
			*variables->get_operator_type(),
			node_type_e::Comma_Separated_Group
		);

		CHECK_VARIABLE_SEQUENCE_NODE(variables, "a", "a");
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("a_{1}, ..., a_{10} = -1;")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_assignation);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Assignation);

	DYNAMIC_CAST(n, ale::ast::AssignationNode, m.node);

	{
		const auto& left = n->get_left_child();
		REQUIRE_NE(left, nullptr);
		REQUIRE_EQ(left->get_node_type(), node_type_e::Sequence);

		DYNAMIC_CAST(variables, ale::ast::SequenceNode, left);
		CHECK(variables->get_operator_type().has_value());
		CHECK_EQ(
			*variables->get_operator_type(),
			node_type_e::Comma_Separated_Group
		);

		CHECK_VARIABLE_SEQUENCE_NODE(variables, "a", "a");
	}
	{
		const auto& right = n->get_right_child();
		CHECK_UNARY_NODE(right, ale::ast::NegativeNode, uint_type, 1);
	}
}

MAIN_TESTS
