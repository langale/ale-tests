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

#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationLetNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/assignation_declaration.hpp>

TEST_CASE("let a = 1")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Keyword_Let, 1);
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Assignation, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_declaration(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Let);

	auto n = DYNAMIC_CAST(ale::ast::DeclarationLetNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Variable);

		auto variable = DYNAMIC_CAST(ale::ast::VariableNode, left);
		CHECK_NE(variable, nullptr);
		CHECK_EQ(variable->get_variable_name(), "a");
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		auto number = DYNAMIC_CAST(ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_NE(number, nullptr);
		CHECK_EQ(number->get_value(), 1);
	}
}

TEST_CASE("let a_{1} = 2")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Keyword_Let, 1);
	add_subscripted_variable(v, "a", {1});
	v.add_token(token_type_e::Assignation, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_declaration(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Let);

	auto n = DYNAMIC_CAST(ale::ast::DeclarationLetNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		auto variable = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, left);
		CHECK_NE(variable, nullptr);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 1);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		auto number = DYNAMIC_CAST(ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_NE(number, nullptr);
		CHECK_EQ(number->get_value(), 2);
	}
}

TEST_CASE("let a_{1}_{2} = 3")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Keyword_Let, 1);
	add_subscripted_variable(v, "a", {1, 2});
	v.add_token(token_type_e::Assignation, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_declaration(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Let);

	auto n = DYNAMIC_CAST(ale::ast::DeclarationLetNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		auto variable = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, left);
		CHECK_NE(variable, nullptr);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 2);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		auto number = DYNAMIC_CAST(ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_NE(number, nullptr);
		CHECK_EQ(number->get_value(), 3);
	}
}

TEST_CASE("let a_{1}_{2}_{3} = 4")
{
	ale::lexer::TokenVector v;
	v.add_token(token_type_e::Keyword_Let, 1);
	add_subscripted_variable(v, "a", {1, 2, 3});
	v.add_token(token_type_e::Assignation, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);

	auto res = ale::parser::parse_declaration(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Declaration_Let);

	auto n = DYNAMIC_CAST(ale::ast::DeclarationLetNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_FALSE(n->is_constant());

	{
		const auto& left = n->get_left_child();
		CHECK_NE(left, nullptr);
		CHECK_EQ(left->get_node_type(), node_type_e::Subscripted_Variable);

		auto variable = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, left);
		CHECK_NE(variable, nullptr);
		CHECK_EQ(variable->get_variable_name(), "a");
		CHECK_EQ(variable->get_num_children(), 3);
	}
	{
		const auto& right = n->get_right_child();
		CHECK_NE(right, nullptr);
		CHECK_EQ(right->get_node_type(), node_type_e::Literal_Unsigned_Integer);

		auto number = DYNAMIC_CAST(ale::ast::LiteralUnsignedIntegerNode, right);
		CHECK_NE(number, nullptr);
		CHECK_EQ(number->get_value(), 4);
	}
}

MAIN_TESTS
