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
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/assignation.hpp>

TEST_CASE("a, b, c = 1;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{0, 0, 0};
		CHECK_CHILDREN(variables, types_var_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("a_{1}, b_{2}, c_{3} = 4;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{1, 1, 1};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 4);
	}
}

TEST_CASE("a_{1}_{2}, b_{3}_{4}, c_{5}_{6} = 7;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{2, 2, 2};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 7);
	}
}

TEST_CASE("a_{1}_{2}_{3}, b_{4}_{5}_{6}, c_{7}_{8}_{9} = 10;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{3, 3, 3};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 10);
	}
}

TEST_CASE("a, b, c = -1;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{0, 0, 0};
		CHECK_CHILDREN(variables, types_var_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_UNARY_NODE(right, ale::ast::NegativeNode, uint_type, 1);
	}
}

TEST_CASE("a_{1}, b_{2}, c_{3} = -4;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{1, 1, 1};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_UNARY_NODE(right, ale::ast::NegativeNode, uint_type, 4);
	}
}

TEST_CASE("a_{1}_{2}, b_{3}_{4}, c_{5}_{6} = -7;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{2, 2, 2};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_UNARY_NODE(right, ale::ast::NegativeNode, uint_type, 7);
	}
}

TEST_CASE("a_{1}_{2}_{3}, b_{4}_{5}_{6}, c_{7}_{8}_{9} = -10;")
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
		REQUIRE_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);

		const StringVec values{"a", "b", "c"};
		const IntVec num_children{3, 3, 3};
		CHECK_CHILDREN(variables, types_subvar_3, values, num_children);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_UNARY_NODE(right, ale::ast::NegativeNode, uint_type, 10);
	}
}

MAIN_TESTS
