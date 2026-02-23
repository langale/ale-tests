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
#include <tests/parser/004/utils.hpp>

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationConstNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/assignation_declaration.hpp>

TEST_CASE("const a_{1}, ..., a_{10}, b, c: u64 = 444;")
{
	ALE_BUILD_AST_TEST_CASE(v, ale::parser::parse_declaration);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Const);

	DYNAMIC_CAST(n, ale::ast::DeclarationConstNode, m.node);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);
		const auto& children = variables->get_children();
		{
			const auto& first = children.at(0);
			CHECK_NE(first, nullptr);
			CHECK_EQ(first->get_node_type(), node_type_e::Variable_Sequence);
			DYNAMIC_CAST(varseq, ale::ast::VariableSequenceNode, first);
			CHECK_VARIABLE_SEQUENCE_NODE(varseq, "a", "a");
		}
		{
			const auto& second = children.at(1);
			CHECK_NE(second, nullptr);
			CHECK_EQ(second->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, second);
			CHECK_EQ(var->get_variable_name(), "b");
		}
		{
			const auto& third = children.at(2);
			CHECK_NE(third, nullptr);
			CHECK_EQ(third->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, third);
			CHECK_EQ(var->get_variable_name(), "c");
		}
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("const b, a_{1}, ..., a_{10}, c: u64 = 444;")
{
	ALE_BUILD_AST_TEST_CASE(v, ale::parser::parse_declaration);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Const);

	DYNAMIC_CAST(n, ale::ast::DeclarationConstNode, m.node);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);
		const auto& children = variables->get_children();
		{
			const auto& first = children.at(0);
			CHECK_NE(first, nullptr);
			CHECK_EQ(first->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, first);
			CHECK_EQ(var->get_variable_name(), "b");
		}
		{
			const auto& second = children.at(1);
			CHECK_NE(second, nullptr);
			CHECK_EQ(second->get_node_type(), node_type_e::Variable_Sequence);
			DYNAMIC_CAST(varseq, ale::ast::VariableSequenceNode, second);
			CHECK_VARIABLE_SEQUENCE_NODE(varseq, "a", "a");
		}
		{
			const auto& third = children.at(2);
			CHECK_NE(third, nullptr);
			CHECK_EQ(third->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, third);
			CHECK_EQ(var->get_variable_name(), "c");
		}
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("const c, b, a_{1}, ..., a_{10}: u64 = 444;")
{
	ALE_BUILD_AST_TEST_CASE(v, ale::parser::parse_declaration);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Const);

	DYNAMIC_CAST(n, ale::ast::DeclarationConstNode, m.node);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);
		const auto& children = variables->get_children();
		{
			const auto& first = children.at(0);
			CHECK_NE(first, nullptr);
			CHECK_EQ(first->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, first);
			CHECK_EQ(var->get_variable_name(), "c");
		}
		{
			const auto& second = children.at(1);
			CHECK_NE(second, nullptr);
			CHECK_EQ(second->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, second);
			CHECK_EQ(var->get_variable_name(), "b");
		}
		{
			const auto& third = children.at(2);
			CHECK_NE(third, nullptr);
			CHECK_EQ(third->get_node_type(), node_type_e::Variable_Sequence);
			DYNAMIC_CAST(varseq, ale::ast::VariableSequenceNode, third);
			CHECK_VARIABLE_SEQUENCE_NODE(varseq, "a", "a");
		}
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("const c_{2}, b, a_{1}, ..., a_{10}: u64 = 444;")
{
	ALE_BUILD_AST_TEST_CASE(v, ale::parser::parse_declaration);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Const);

	DYNAMIC_CAST(n, ale::ast::DeclarationConstNode, m.node);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);
		const auto& children = variables->get_children();
		{
			const auto& first = children.at(0);
			CHECK_NE(first, nullptr);
			CHECK_EQ(first->get_node_type(), node_type_e::Subscripted_Variable);
			DYNAMIC_CAST(var, ale::ast::SubscriptedVariableNode, first);
			CHECK_EQ(var->get_variable_name(), "c");
			CHECK_NE(var->get_num_children(), 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_NE(second, nullptr);
			CHECK_EQ(second->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, second);
			CHECK_EQ(var->get_variable_name(), "b");
		}
		{
			const auto& third = children.at(2);
			CHECK_NE(third, nullptr);
			CHECK_EQ(third->get_node_type(), node_type_e::Variable_Sequence);
			DYNAMIC_CAST(varseq, ale::ast::VariableSequenceNode, third);
			CHECK_VARIABLE_SEQUENCE_NODE(varseq, "a", "a");
		}
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("const c_{2}, b, a_{1}, ..., a_{10}, d_{5}_{8}: u64 = 444;")
{
	ALE_BUILD_AST_TEST_CASE(v, ale::parser::parse_declaration);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Const);

	DYNAMIC_CAST(n, ale::ast::DeclarationConstNode, m.node);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Comma_Separated_Group);

		DYNAMIC_CAST(variables, ale::ast::CommaSeparatedGroupNode, left);
		CHECK_EQ(variables->get_num_children(), 3);
		const auto& children = variables->get_children();
		{
			const auto& first = children.at(0);
			CHECK_NE(first, nullptr);
			CHECK_EQ(first->get_node_type(), node_type_e::Subscripted_Variable);
			DYNAMIC_CAST(var, ale::ast::SubscriptedVariableNode, first);
			CHECK_EQ(var->get_variable_name(), "c");
			CHECK_NE(var->get_num_children(), 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_NE(second, nullptr);
			CHECK_EQ(second->get_node_type(), node_type_e::Variable);
			DYNAMIC_CAST(var, ale::ast::VariableNode, second);
			CHECK_EQ(var->get_variable_name(), "b");
		}
		{
			const auto& third = children.at(2);
			CHECK_NE(third, nullptr);
			CHECK_EQ(third->get_node_type(), node_type_e::Variable_Sequence);
			DYNAMIC_CAST(varseq, ale::ast::VariableSequenceNode, third);
			CHECK_VARIABLE_SEQUENCE_NODE(varseq, "a", "a");
		}
		{
			const auto& fourth = children.at(3);
			CHECK_NE(fourth, nullptr);
			CHECK_EQ(
				fourth->get_node_type(), node_type_e::Subscripted_Variable
			);
			DYNAMIC_CAST(var, ale::ast::SubscriptedVariableNode, fourth);
			CHECK_EQ(var->get_variable_name(), "d");
			CHECK_NE(var->get_num_children(), 2);
		}
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		DYNAMIC_CAST(number, ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_EQ(number->get_value(), 1);
	}
}

MAIN_TESTS
