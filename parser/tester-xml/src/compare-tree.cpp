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

#if defined DEBUG
#include <cassert>
#endif
#include <expected>
#include <vector>

#include <ale/ast/node.hpp>
#include <ale/ast/n-ary-node.hpp>
#include <ale/ast/ternary-node.hpp>
#include <ale/ast/binary-node.hpp>
#include <ale/ast/unary-node.hpp>
#include <ale/ast/utils/node-is-type.hpp>
#include <ale/ast/structure-nodes/function-node.hpp>
#include <ale/ast/utils/node-type-to-string.hpp>

#include "parser/tester-xml/src/utils.hpp"
#include "parser/tester-xml/src/compare-attributes.hpp"
#include "parser/tester-xml/src/compare-result.hpp"

namespace tester {

#define STATIC_CAST(var, type, N)                                              \
	auto var = static_cast<ale::ast::type *>(N.get());

#define FORMAT(...)                                                            \
	std::string                                                                \
	{                                                                          \
		std::format(__VA_ARGS__).c_str()                                       \
	}

CompareResult compare_trees(
	std::vector<size_t>& branch,
	const std::unique_ptr<ale::ast::Node>& received_tree,
	const std::unique_ptr<ale::ast::Node>& expected_tree,
	const std::string_view tab
);

CompareResult compare_nodes(
	[[maybe_unused]] std::vector<size_t>& branch,
	[[maybe_unused]] const ale::ast::FunctionNode& received_tree,
	[[maybe_unused]] const ale::ast::FunctionNode& expected_tree,
	[[maybe_unused]] const std::string_view tab
)
{
	/// TODO: implement comparison
	/*
	const size_t N = received_tree.get_num_paramaters();
	for (size_t i = 0; i < N; ++i) {
		const auto& rec_child = received_tree.get_parameter(i);
		const auto& exo_child = expected_tree.get_parameter(i);

		branch.push_back(i);
		auto res = compare_trees(branch, rec_child, exp_child, tab);
		branch.pop_back();

		if (not res) {
			return make_bad_compare_result(std::move(res.error()));
		}
	}
	*/
	return make_good_compare_result(true);
}

CompareResult compare_trees(
	std::vector<size_t>& branch,
	const std::unique_ptr<ale::ast::Node>& received_tree,
	const std::unique_ptr<ale::ast::Node>& expected_tree,
	const std::string_view tab
)
{
	if (received_tree == nullptr) {
		return make_bad_compare_result(FORMAT(
			"{}In received branch [{}], the node is null.\n", tab, branch
		));
	}
	if (expected_tree == nullptr) {
		return make_bad_compare_result(FORMAT(
			"{}In expected branch [{}], the node is null.\n", tab, branch
		));
	}

	const auto received_type = received_tree->get_node_type();
	const auto expected_type = expected_tree->get_node_type();
	if (received_type != expected_type) {
#if defined DEBUG
		assert(branch == branch);
#endif

		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, the node types do not coincide.\n", tab, branch
			) +
			FORMAT("{}    Received type: {}.\n", tab, received_type) +
			FORMAT("{}    Expected type: {}.\n", tab, expected_type)
		);
	}

	auto comp_attrs =
		compare_attributes(branch, received_tree, expected_tree, tab);
	if (not comp_attrs.has_value()) {
		return make_bad_compare_result(std::move(comp_attrs.error()));
	}

	if (ale::ast::is_node_n_ary(received_type)) {
		STATIC_CAST(const received_node, NAryNode, received_tree);
		STATIC_CAST(const expected_node, NAryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const size_t n_children_received = received_node->get_num_children();
		const size_t n_children_expected = expected_node->get_num_children();
		if (n_children_received != n_children_expected) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, the number of children do not "
					"coincide.\n",
					tab,
					branch
				) +
				FORMAT("{}Number of children:\n", tab) +
				FORMAT("{}    Received: {}.\n", tab, n_children_received) +
				FORMAT("{}    Expected: {}.\n", tab, n_children_expected)
			);
		}

		branch.push_back(0);
		for (size_t i = 0; i < n_children_received; ++i) {
			const auto& received_child = received_node->get_child(i);
			const auto& expected_child = expected_node->get_child(i);
			branch.back() = i;
			auto res =
				compare_trees(branch, received_child, expected_child, tab);
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}
		branch.pop_back();
	}
	else if (ale::ast::is_node_ternary(received_type)) {
		STATIC_CAST(const received_node, TernaryNode, received_tree);
		STATIC_CAST(const expected_node, TernaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_1st = received_node->get_first_child();
		const bool rec1_null = rec_1st == nullptr;
		const auto& exp_1st = expected_node->get_first_child();
		const bool exp1_null = exp_1st == nullptr;
		if (rec1_null != exp1_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of first child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, rec1_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, exp1_null)
			);
		}
		if (rec_1st != nullptr) {
			branch.push_back(0);
			auto res = compare_trees(branch, rec_1st, exp_1st, tab);
			branch.pop_back();
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}

		const auto& rec_2nd = received_node->get_second_child();
		const bool rec2_null = rec_2nd == nullptr;
		const auto& exp_2nd = expected_node->get_second_child();
		const bool exp2_null = exp_2nd == nullptr;
		if (rec2_null != exp2_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of second "
					"child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, rec2_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, exp2_null)
			);
		}
		if (rec_2nd != nullptr) {
			branch.push_back(1);
			auto res = compare_trees(branch, rec_2nd, rec_2nd, tab);
			branch.pop_back();
			if (not res.has_value()) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}

		const auto& rec_3rd = received_node->get_third_child();
		const bool rec3_null = rec_3rd == nullptr;
		const auto& exp_3rd = expected_node->get_third_child();
		const bool exp3_null = exp_3rd == nullptr;
		if (rec3_null != exp3_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of third child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, rec3_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, exp3_null)
			);
		}
		if (rec_3rd != nullptr) {
			branch.push_back(2);
			auto res = compare_trees(branch, rec_3rd, rec_3rd, tab);
			branch.pop_back();
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}
	}
	else if (ale::ast::is_node_binary(received_type)) {
		STATIC_CAST(const received_node, BinaryNode, received_tree);
		STATIC_CAST(const expected_node, BinaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_left = received_node->get_left_child();
		const bool recl_null = rec_left == nullptr;
		const auto& exp_left = expected_node->get_left_child();
		const bool expl_null = exp_left == nullptr;
		if (recl_null != expl_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of left child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, recl_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, expl_null)
			);
		}
		if (rec_left != nullptr) {
			branch.push_back(0);
			auto res = compare_trees(branch, rec_left, exp_left, tab);
			branch.pop_back();
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}

		const auto& rec_right = received_node->get_right_child();
		const bool recr_null = rec_right == nullptr;
		const auto& exp_right = expected_node->get_right_child();
		const bool expr_null = exp_right == nullptr;
		if (recr_null != expr_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of right child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, recr_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, expr_null)
			);
		}
		if (rec_right != nullptr) {
			branch.push_back(1);
			auto res = compare_trees(branch, rec_right, rec_right, tab);
			branch.pop_back();
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}
	}
	else if (ale::ast::is_node_unary(received_type)) {
		STATIC_CAST(received_node, UnaryNode, received_tree);
		STATIC_CAST(expected_node, UnaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_child = received_node->get_child();
		const bool rec_null = rec_child == nullptr;
		const auto& exp_child = expected_node->get_child();
		const bool exp_null = exp_child == nullptr;
		if (rec_null != exp_null) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in existence of child.\n",
					tab,
					branch
				) +
				FORMAT("{}    Received, nullptr? {}.\n", tab, rec_null) +
				FORMAT("{}    Expected, nullptr? {}.\n", tab, exp_null)
			);
		}
		if (rec_child != nullptr) {
			branch.push_back(0);
			auto res = compare_trees(branch, rec_child, exp_child, tab);
			branch.pop_back();
			if (not res) {
				return make_bad_compare_result(std::move(res.error()));
			}
		}
	}
	else if (ale::ast::is_node_hybrid(received_type)) {
		if (received_type == ale::ast::node_type_e::Function) {
			STATIC_CAST(received_node, FunctionNode, received_tree);
			STATIC_CAST(expected_node, FunctionNode, expected_tree);
			auto res =
				compare_nodes(branch, *received_node, *expected_node, tab);
			if (not res) {
				return res;
			}
		}
	}

	return make_good_compare_result(true);
}

CompareResult compare_trees(
	const std::unique_ptr<ale::ast::Node>& received_tree,
	const std::unique_ptr<ale::ast::Node>& expected_tree,
	const std::string_view tab
)
{
	std::vector<size_t> branch;
	return compare_trees(branch, received_tree, expected_tree, tab);
}
} // namespace tester
