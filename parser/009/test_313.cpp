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

#include <tests/parser/009/utils.hpp>

#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 + a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} + 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Addition);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Addition, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 - a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} - 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Subtraction);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Subtraction, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 * a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} * 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Multiplication);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Multiplication, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 / a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} / 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Division);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Division, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 ^ a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} ^ 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Exponentiation);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Exponentiation, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 % a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} % 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Arithmetic_Modulus);
	DYNAMIC_CAST(arithmetic, ale::ast::Arithmetic_Modulus, m.node);

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
	);
	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
	);

	const auto& children = arithmetic->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);
	}
	{
		const auto& second = children.at(1);
		REQUIRE_EQ(first->get_node_type(), node_type_e::Comparison_Greater_Equal);
		DYNAMIC_CAST(comp2, ale::ast::Comparison_Greater_Equal, first);
		const auto& children2 = comp2->get_children();
		{
			const auto& first2 = children2.at(0);
			CHECK_VARIABLE_SEQUENCE_NODE(first2, varseq_ab);
		}
		{
			const auto& second2 = children2.at(1);
			const ValVec vals{"b"sv, "c"sv};
			const StringVec types{subvar_type, subvar_type};
			const IntVec num_children{1, 1};
			CHECK_COMPARISON_GE(second2, varseq_cd);
		}
		{
			const auto& third2 = children2.at(2);
			CHECK_VARIABLE_SEQUENCE_NODE(third2, varseq_cd);
		}
	}
	{
		const auto& third = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);
	}
}

// ---------------------------------------------------------------------
MAIN_TESTS
