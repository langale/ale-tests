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
#include <tests/parser/002/utils.hpp>

#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variables.hpp>
#include <ale/detail/any_type.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE("a")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);

	{
		auto res = ale::parser::parse_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Variable);
		CHECK_EQ(m.next_token, 1);

		auto n = DYNAMIC_CAST(ale::ast::VariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
	}
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Variable);
		CHECK_EQ(m.next_token, 1);

		auto n = DYNAMIC_CAST(ale::ast::VariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
	}
}

TEST_CASE("a_{1}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("1", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);

	{
		auto res = ale::parser::parse_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Variable);
		CHECK_EQ(m.next_token, 1);

		auto n = DYNAMIC_CAST(ale::ast::VariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
	}
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 5);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 1);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 5);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 1);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
	}
}

TEST_CASE("a_{1}_{2}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("1", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("2", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);

	{
		auto res = ale::parser::parse_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Variable);
		CHECK_EQ(m.next_token, 1);

		auto n = DYNAMIC_CAST(ale::ast::VariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
	}
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 9);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 2);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_CHILD_NODE(second, int_type, 2);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 9);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 2);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_CHILD_NODE(second, int_type, 2);
		}
	}
}

TEST_CASE("a_{1}_{2}_{3}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("1", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("2", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);
	v.add_token(token_type_e::Underscore, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Left, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token("3", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Curly_Bracket_Right, 1);

	{
		auto res = ale::parser::parse_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Variable);
		CHECK_EQ(m.next_token, 1);

		auto n = DYNAMIC_CAST(ale::ast::VariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
	}
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 13);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 3);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_CHILD_NODE(second, int_type, 2);
		}
		{
			const auto& third = children.at(2);
			CHECK_CHILD_NODE(third, int_type, 3);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 13);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 3);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			CHECK_CHILD_NODE(first, int_type, 1);
		}
		{
			const auto& second = children.at(1);
			CHECK_CHILD_NODE(second, int_type, 2);
		}
		{
			const auto& third = children.at(2);
			CHECK_CHILD_NODE(third, int_type, 3);
		}
	}
}

MAIN_TESTS
