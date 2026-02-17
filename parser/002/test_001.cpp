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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variables.hpp>
#include <ale/detail/any_type.hpp>

using UnmatchedRule = ale::parser::UnmatchedRule;
using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
using StringVec = std::vector<std::string>;
using BoolVec = std::vector<bool>;
using IntVec = std::vector<uint64_t>;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE("a_{1 + 2}")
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
		CHECK_EQ(m.next_token, 7);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 1);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 7);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 1);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
	}
}

TEST_CASE("a_{1 + 2}_{3 * 4}")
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
	v.add_token(token_type_e::Op_Asterisk, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("4", token_type_e::Literal_Number, 1);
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
		CHECK_EQ(n->get_num_children(), 2);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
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
		CHECK_EQ(n->get_num_children(), 2);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
	}
}

TEST_CASE("a_{1 + 2}_{3 * 4}_{5 / 6}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
	v.add_token(token_type_e::Op_Asterisk, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("4", token_type_e::Literal_Number, 1);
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
	v.add_token("5", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Slash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("6", token_type_e::Literal_Number, 1);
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
		CHECK_EQ(m.next_token, 19);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 3);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 19);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 3);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
	}
}

TEST_CASE("a_{1 + 2}_{3 * 4}_{5 / 6}_{7 - 8}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	v.add_token(token_type_e::Underscore, 1);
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
	v.add_token(token_type_e::Op_Asterisk, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("4", token_type_e::Literal_Number, 1);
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
	v.add_token("5", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Slash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("6", token_type_e::Literal_Number, 1);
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
	v.add_token("7", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Dash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
	}
	v.add_token("8", token_type_e::Literal_Number, 1);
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
		CHECK_EQ(m.next_token, 25);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 4);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 25);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 4);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
	}
}

TEST_CASE("a_{1 + 2}_{3 * 4}_{5 / 6}_{7 - 8}_{9 ^ 10}")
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
	v.add_token(token_type_e::Op_Asterisk, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("4", token_type_e::Literal_Number, 1);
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
	v.add_token("5", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Slash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("6", token_type_e::Literal_Number, 1);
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
	v.add_token("7", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Dash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
	}
	v.add_token("8", token_type_e::Literal_Number, 1);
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
	v.add_token("9", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Circumflex, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}
	v.add_token("10", token_type_e::Literal_Number, 1);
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
		CHECK_EQ(m.next_token, 31);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 5);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
		{
			const auto& fifth = children.at(4);
			const StringVec types{int_type, int_type};
			const IntVec values{9, 10};
			CHECK_EXPONENTIATION(fifth, types, values);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 31);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 5);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
		{
			const auto& fifth = children.at(4);
			const StringVec types{int_type, int_type};
			const IntVec values{9, 10};
			CHECK_EXPONENTIATION(fifth, types, values);
		}
	}
}

TEST_CASE("a_{1 + 2}_{3 * 4}_{5 / 6}_{7 - 8}_{9 ^ 10}_{11 % 12}")
{
	ale::lexer::TokenVector v;
	v.add_token("a", token_type_e::Identifier, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
		const UnmatchedRule unmatched = std::get<UnmatchedRule>(res);
		CHECK_EQ(unmatched.rule, rule_e::Parse_Subscripted_Variable);
	}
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
	v.add_token(token_type_e::Op_Plus, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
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
	v.add_token(token_type_e::Op_Asterisk, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("4", token_type_e::Literal_Number, 1);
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
	v.add_token("5", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Slash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_3);
	}
	v.add_token("6", token_type_e::Literal_Number, 1);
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
	v.add_token("7", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Dash, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_2);
	}
	v.add_token("8", token_type_e::Literal_Number, 1);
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
	v.add_token("9", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Circumflex, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}
	v.add_token("10", token_type_e::Literal_Number, 1);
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
	v.add_token("11", token_type_e::Literal_Number, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Subscripted_Variable);
	}
	v.add_token(token_type_e::Op_Percentage, 1);
	{
		auto res = ale::parser::parse_subscripted_variable(v, 0);
		CHECK(ale::parser::result_is_match_error(res));
		const MatchError err = std::get<MatchError>(res);
		CHECK_EQ(err.errors.front(), error_e::Unexpected_End_Of_Program);
		CHECK_EQ(err.rules.front(), rule_e::Parse_Expression_Arithmetic_4);
	}
	v.add_token("12", token_type_e::Literal_Number, 1);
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
		CHECK_EQ(m.next_token, 37);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 6);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
		{
			const auto& fifth = children.at(4);
			const StringVec types{int_type, int_type};
			const IntVec values{9, 10};
			CHECK_EXPONENTIATION(fifth, types, values);
		}
		{
			const auto& sixth = children.at(5);
			const StringVec types{int_type, int_type};
			const IntVec values{11, 12};
			CHECK_MODULUS(sixth, types, values);
		}
	}
	{
		auto res = ale::parser::parse_subscripted_variable_or_variable(v, 0);
		CHECK(ale::parser::result_is_matched_rule(res));

		MatchedRule m = std::move(std::get<MatchedRule>(res));
		CHECK_EQ(m.node->get_node_type(), node_type_e::Subscripted_Variable);
		CHECK_EQ(m.next_token, 37);

		auto n = DYNAMIC_CAST(ale::ast::SubscriptedVariableNode, m.node);
		CHECK_EQ(n->get_variable_name(), "a");
		CHECK_EQ(n->get_num_children(), 6);

		const auto& children = n->get_children();
		{
			const auto& first = children.at(0);
			const StringVec types{int_type, int_type};
			const IntVec values{1, 2};
			CHECK_ADDITION(first, types, values);
		}
		{
			const auto& second = children.at(1);
			const StringVec types{int_type, int_type};
			const IntVec values{3, 4};
			CHECK_MULTIPLICATION(second, types, values);
		}
		{
			const auto& third = children.at(2);
			const StringVec types{int_type, int_type};
			const IntVec values{5, 6};
			CHECK_DIVISION(third, types, values);
		}
		{
			const auto& fourth = children.at(3);
			const StringVec types{int_type, int_type};
			const IntVec values{7, 8};
			CHECK_SUBTRACTION(fourth, types, values);
		}
		{
			const auto& fifth = children.at(4);
			const StringVec types{int_type, int_type};
			const IntVec values{9, 10};
			CHECK_EXPONENTIATION(fifth, types, values);
		}
		{
			const auto& sixth = children.at(5);
			const StringVec types{int_type, int_type};
			const IntVec values{11, 12};
			CHECK_MODULUS(sixth, types, values);
		}
	}
}

MAIN_TESTS
