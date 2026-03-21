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

#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/assignation.hpp>

TEST_CASE("a = 1;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Variable);

		DYNAMIC_CAST(variable, ale::ast::VariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_NE(right_w, nullptr);

		DYNAMIC_CAST(right, ale::ast::LiteralUnsignedIntegerNode, right_w);
		CHECK_EQ(right->get_value(), 1);
	}
}

TEST_CASE("a_{1} = 2;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 1);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_NE(right_w, nullptr);

		DYNAMIC_CAST(right, ale::ast::LiteralUnsignedIntegerNode, right_w);
		CHECK_EQ(right->get_value(), 2);
	}
}

TEST_CASE("a_{1}_{2} = 3;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 2);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_NE(right_w, nullptr);

		DYNAMIC_CAST(right, ale::ast::LiteralUnsignedIntegerNode, right_w);
		CHECK_EQ(right->get_value(), 3);
	}
}

TEST_CASE("a_{1}_{2}_{3} = 4;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 3);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_NE(right_w, nullptr);

		DYNAMIC_CAST(right, ale::ast::LiteralUnsignedIntegerNode, right_w);
		CHECK_EQ(right->get_value(), 4);
	}
}

TEST_CASE("a = -1;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Variable);

		DYNAMIC_CAST(variable, ale::ast::VariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_UNARY_NODE(right_w, ale::ast::NegativeNode, uint_type, 1);
	}
}

TEST_CASE("a_{1} = -2;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 1);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_UNARY_NODE(right_w, ale::ast::NegativeNode, uint_type, 2);
	}
}

TEST_CASE("a_{1}_{2} = -3;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 2);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_UNARY_NODE(right_w, ale::ast::NegativeNode, uint_type, 3);
	}
}

TEST_CASE("a_{1}_{2}_{3} = -4;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		DYNAMIC_CAST(variable, ale::ast::SubscriptedVariableNode, left);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 3);
	}
	{
		const auto& right_w = n->get_right_child();
		CHECK_UNARY_NODE(right_w, ale::ast::NegativeNode, uint_type, 4);
	}
}

MAIN_TESTS
