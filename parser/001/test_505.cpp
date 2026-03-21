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
 *     lluis.alemany.puigEqualgmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#include <tests/parser/001/utils.hpp>

#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

// ---------------------------------------------------------------------

TEST_CASE("(10 >= 100) > 200 >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_2, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{200, 300};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
}

TEST_CASE("(10 >= 100) > 200 and 201 >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_2, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{201, 300};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
}

TEST_CASE("10 >= (100 > 200) >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, uint_type, 10);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{100, 200};
		CHECK_COMPARISON_GT(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, uint_type, 300);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("(10 >= 50 >= 100) > 200 >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 50, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_3, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{200, 300};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
}

TEST_CASE("(10 >= 50 >= 100) > 200 and 201 >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 50, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_3, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{201, 300};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
}

TEST_CASE("10 >= 50 >= (100 > 200) >= 300")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, uint_type, 10);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, uint_type, 50);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{100, 200};
		CHECK_COMPARISON_GT(third, types_uint_2, values);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_CHILD_NODE(fourth, uint_type, 300);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("(10 >= 100) > 200 >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_2, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{200, 300, 400};
		CHECK_COMPARISON_GE(second, types_uint_3, values);
	}
}

TEST_CASE("(10 >= 100) > 200 and 201 >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_2, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{201, 300, 400};
		CHECK_COMPARISON_GE(second, types_uint_3, values);
	}
}

TEST_CASE("10 >= (100 > 200) >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, uint_type, 10);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{100, 200};
		CHECK_COMPARISON_GT(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, uint_type, 300);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_CHILD_NODE(fourth, uint_type, 400);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("(10 >= 50 >= 100) > 200 >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 50, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_3, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{200, 300, 400};
		CHECK_COMPARISON_GE(second, types_uint_3, values);
	}
}

TEST_CASE("(10 >= 50 >= 100) > 200 and 201 >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Than);

		DYNAMIC_CAST(gt, ale::ast::ComparisonGreaterThanNode, first);
		const auto& children_gt = gt->get_children();
		{
			const auto& first_gt = children_gt.at(0);
			const IntVec values{10, 50, 100};
			CHECK_COMPARISON_GE(first_gt, types_uint_3, values);
		}
		{
			const auto& second_gt = children_gt.at(1);
			CHECK_CHILD_NODE(second_gt, uint_type, 200);
		}
	}
	{
		const auto& second = children.at(1);
		const IntVec values{201, 300, 400};
		CHECK_COMPARISON_GE(second, types_uint_3, values);
	}
}

TEST_CASE("10 >= 50 >= (100 > 200) >= 300 >= 400")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, uint_type, 10);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, uint_type, 50);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{100, 200};
		CHECK_COMPARISON_GT(third, types_uint_2, values);
	}
	{
		const auto& fourth = children.at(3);
		CHECK_CHILD_NODE(fourth, uint_type, 300);
	}
	{
		const auto& fifth = children.at(4);
		CHECK_CHILD_NODE(fifth, uint_type, 400);
	}
}

MAIN_TESTS
