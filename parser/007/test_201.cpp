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

#include <tests/parser/007/utils.hpp>

#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("true and not a")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, var_type, val, 0);
	}
}

TEST_CASE("a and not false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "a");
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

TEST_CASE("true and (not a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, var_type, val, 0);
	}
}

TEST_CASE("a and (not false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "a");
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("true and not a_{1}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, subvar_type, val, 1);
	}
}

TEST_CASE("a_{1} and not false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "a", 1);
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

TEST_CASE("true and (not a_{1})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, subvar_type, val, 1);
	}
}

TEST_CASE("a_{1} and (not false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "a", 1);
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("true and not a_{1}_{2}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, subvar_type, val, 2);
	}
}

TEST_CASE("a_{1}_{2} and not false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "a", 2);
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

TEST_CASE("true and (not a_{1}_{2})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_TRUE_NODE(first);
	}
	{
		const auto& second = children.at(1);
		const Val val{"a"sv};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, subvar_type, val, 2);
	}
}

TEST_CASE("a_{1}_{2} and (not false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "a", 2);
	}
	{
		const auto& second = children.at(1);
		const Val val{false};
		CHECK_UNARY_NODE(second, ale::ast::NegationNode, bool_type, val, 0);
	}
}

MAIN_TESTS
