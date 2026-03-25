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

#include <vector>
#include <print>

#include <ale/ast/Node.hpp>
#include <ale/ast/NAryNode.hpp>
#include <ale/ast/TernaryNode.hpp>
#include <ale/ast/BinaryNode.hpp>
#include <ale/ast/UnaryNode.hpp>
#include <ale/ast/ZeroAryNode.hpp>
#include <ale/ast/utils/node_is_type.hpp>

#include <tests/parser/tester_xml/src/utils.hpp>
#include <tests/parser/tester_xml/src/compare_attributes.hpp>

namespace tester {

#define DYNAMIC_CAST(var, type, N)                                             \
	auto var = dynamic_cast<ale::ast::type *>(N.get());

bool compare_trees(
	std::vector<size_t> branch,
	const std::unique_ptr<ale::ast::Node>& received_tree,
	const std::unique_ptr<ale::ast::Node>& expected_tree
)
{
	if (received_tree == nullptr) {
		std::println(
			"            In received branch [{}], the node is null.", branch
		);
		return false;
	}
	if (expected_tree == nullptr) {
		std::println(
			"            In expected branch [{}], the node is null.", branch
		);
		return false;
	}

	const auto received_type = received_tree->get_node_type();
	const auto expected_type = expected_tree->get_node_type();
	if (received_type != expected_type) {
#if defined DEBUG
		assert(branch == branch);
#endif
		std::println(
			"            In branch [{}], the node types do not coincide.",
			branch
		);
		std::println("                Received type: {}.", received_type);
		std::println("                Expected type: {}.", expected_type);
		return false;
	}

	if (not compare_attributes(branch, received_tree, expected_tree)) {
		std::println(
			"            In branch [{}], the attributes do not coincide.",
			branch
		);
		return false;
	}

	if (ale::ast::is_node_n_ary(received_type)) {
		DYNAMIC_CAST(received_node, NAryNode, received_tree);
		DYNAMIC_CAST(expected_node, NAryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const size_t n_children_received = received_node->get_num_children();
		const size_t n_children_expected = expected_node->get_num_children();
		if (n_children_received != n_children_expected) {
			std::println(
				"            n branch [{}], the number of children do not "
				"coincide.",
				branch
			);
			std::println("            Number of children:");
			std::println("                Received: {}.", n_children_received);
			std::println("                Expected: {}.", n_children_expected);
			return false;
		}

		branch.push_back(0);
		for (size_t i = 0; i < n_children_received; ++i) {
			const auto& received_child = received_node->get_child(i);
			const auto& expected_child = expected_node->get_child(i);
			branch.back() = i;
			if (not compare_trees(branch, received_child, expected_child)) {
				return false;
			}
		}
		branch.pop_back();
	}
	else if (ale::ast::is_node_ternary(received_type)) {
		DYNAMIC_CAST(received_node, TernaryNode, received_tree);
		DYNAMIC_CAST(expected_node, TernaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_1st = received_node->get_first_child();
		const auto& exp_1st = expected_node->get_first_child();
		if ((rec_1st == nullptr) != (exp_1st == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of first "
				"child.",
				branch
			);
			std::println(
				"                Received, nullptr? {}.", rec_1st == nullptr
			);
			std::println(
				"                Expected, nullptr? {}.", exp_1st == nullptr
			);
			return false;
		}
		if (rec_1st != nullptr) {
			branch.push_back(0);
			const auto res = compare_trees(branch, rec_1st, exp_1st);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}

		const auto& rec_2nd = received_node->get_second_child();
		const auto& exp_2nd = expected_node->get_second_child();
		if ((rec_2nd == nullptr) != (exp_2nd == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of second "
				"child.",
				branch
			);
			std::println(
				"            Received, nullptr? {}.", rec_2nd == nullptr
			);
			std::println(
				"            Expected, nullptr? {}.", exp_2nd == nullptr
			);
			return false;
		}
		if (rec_2nd != nullptr) {
			branch.push_back(1);
			const auto res = compare_trees(branch, rec_2nd, rec_2nd);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}

		const auto& rec_3rd = received_node->get_third_child();
		const auto& exp_3rd = expected_node->get_third_child();
		if ((rec_3rd == nullptr) != (exp_3rd == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of third "
				"child.",
				branch
			);
			std::println(
				"                Received, nullptr? {}.", rec_3rd == nullptr
			);
			std::println(
				"                Expected, nullptr? {}.", exp_3rd == nullptr
			);
			return false;
		}
		if (rec_3rd != nullptr) {
			branch.push_back(2);
			const auto res = compare_trees(branch, rec_3rd, rec_3rd);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}
	}
	else if (ale::ast::is_node_binary(received_type)) {
		DYNAMIC_CAST(received_node, BinaryNode, received_tree);
		DYNAMIC_CAST(expected_node, BinaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_left = received_node->get_left_child();
		const auto& exp_left = expected_node->get_left_child();
		if ((rec_left == nullptr) != (exp_left == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of left "
				"child.",
				branch
			);
			std::println(
				"            Received, nullptr? {}.", rec_left == nullptr
			);
			std::println(
				"            Expected, nullptr? {}.", exp_left == nullptr
			);
			return false;
		}
		if (rec_left != nullptr) {
			branch.push_back(0);
			const auto res = compare_trees(branch, rec_left, exp_left);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}

		const auto& rec_right = received_node->get_right_child();
		const auto& exp_right = expected_node->get_right_child();
		if ((rec_right == nullptr) != (exp_right == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of right "
				"child.",
				branch
			);
			std::println(
				"            Received, nullptr? {}.", rec_right == nullptr
			);
			std::println(
				"            Expected, nullptr? {}.", exp_right == nullptr
			);
			return false;
		}
		if (rec_right != nullptr) {
			branch.push_back(1);
			const auto res = compare_trees(branch, rec_right, rec_right);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}
	}
	else if (ale::ast::is_node_unary(received_type)) {
		DYNAMIC_CAST(received_node, UnaryNode, received_tree);
		DYNAMIC_CAST(expected_node, UnaryNode, expected_tree);
#if defined DEBUG
		assert(received_node != nullptr);
		assert(expected_node != nullptr);
#endif

		const auto& rec_child = received_node->get_child();
		const auto& exp_child = expected_node->get_child();
		if ((rec_child == nullptr) != (exp_child == nullptr)) {
			std::println(
				"            In branch [{}], mismatch in existence of child.",
				branch
			);
			std::println(
				"            Received, nullptr? {}.", rec_child == nullptr
			);
			std::println(
				"            Expected, nullptr? {}.", exp_child == nullptr
			);
			return false;
		}
		if (rec_child != nullptr) {
			branch.push_back(0);
			const auto res = compare_trees(branch, rec_child, exp_child);
			branch.pop_back();
			if (not res) {
				return false;
			}
		}
	}

	return true;
}

bool compare_trees(
	const std::unique_ptr<ale::ast::Node>& received_tree,
	const std::unique_ptr<ale::ast::Node>& expected_tree
)
{
	return compare_trees({}, received_tree, expected_tree);
}
} // namespace tester
