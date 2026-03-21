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
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("1 + a >= 3 and b >= 5 + 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_ADDITION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_ADDITION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 - a >= 3 and b >= 5 - 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_SUBTRACTION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_SUBTRACTION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 * a >= 3 and b >= 5 * 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_MULTIPLICATION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_MULTIPLICATION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 / a >= 3 and b >= 5 / 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_DIVISION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_DIVISION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 ^ a >= 3 and b >= 5 ^ 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_EXPONENTIATION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_EXPONENTIATION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 % a >= 3 and b >= 5 % 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, var_type};
			const IntVec num_children{0, 0};
			CHECK_MODULUS(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_VARIABLE_NODE(comp_first, "b");
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_MODULUS(comp_second, types, vals, num_children);
		}
	}
}

// ---------------------------------------------------------------------

TEST_CASE("1 + a_{1} >= 3 and b_{2}_{7} >= 5 + 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_ADDITION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_ADDITION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 - a_{1} >= 3 and b_{2}_{7} >= 5 - 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_SUBTRACTION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_SUBTRACTION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 * a_{1} >= 3 and b_{2}_{7} >= 5 * 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_MULTIPLICATION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_MULTIPLICATION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 / a_{1} >= 3 and b_{2}_{7} >= 5 / 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_DIVISION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_DIVISION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 ^ a_{1} >= 3 and b_{2}_{7} >= 5 ^ 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_EXPONENTIATION(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_EXPONENTIATION(comp_second, types, vals, num_children);
		}
	}
}

TEST_CASE("1 % a_{1} >= 3 and b_{2}_{7} >= 5 % 6")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	CHECK_EQ(n->get_num_children(), 2);
	const auto& and_children = n->get_children();
	{
		const auto& and_first = and_children.at(0);
		CHECK_EQ(and_first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_first);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			const ValVec vals{1ull, "a"sv};
			const StringVec types{uint_type, subvar_type};
			const IntVec num_children{0, 1};
			CHECK_MODULUS(comp_first, types, vals, num_children);
		}
		{
			const auto& comp_second = comp_children.at(1);
			CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(comp_second, 3);
		}
	}
	{
		const auto& and_second = and_children.at(1);
		CHECK_EQ(
			and_second->get_node_type(), node_type_e::Comparison_Greater_Equal
		);
		DYNAMIC_CAST(comp, ale::ast::ComparisonGreaterEqualNode, and_second);
		CHECK_EQ(comp->get_num_children(), 2);
		const auto& comp_children = comp->get_children();
		{
			const auto& comp_first = comp_children.at(0);
			CHECK_SUBSCRIPTED_VARIABLE_NODE(comp_first, "b", 2);
		}
		{
			const auto& comp_second = comp_children.at(1);
			const ValVec vals{5ull, 6ull};
			const StringVec types{uint_type, uint_type};
			const IntVec num_children{0, 0};
			CHECK_MODULUS(comp_second, types, vals, num_children);
		}
	}
}

MAIN_TESTS
