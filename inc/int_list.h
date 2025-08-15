/**
 * @file int_list.hpp
 * @brief Minimal singly linked list of integers without using the C/C++ standard library.
 *
 * Features:
 *   - append(int value)            : O(1) push-back to tail
 *   - remove_first(int* out_value) : O(1) pop-front from head
 *   - is_empty(), size(), clear()
 *
 * Constraints:
 *   - No standard headers or std:: types are used.
 *   - Memory is managed via plain new/delete.
 */

namespace intlist {

/// Status codes returned by list operations.
enum ListStatus {
    LIST_OK = 0,                ///< Operation succeeded.
    LIST_EMPTY = 1,             ///< Operation requires a non-empty list, but it was empty.
    LIST_ALLOCATION_FAILED = 2  ///< Memory allocation failed during append.
};

/**
 * @brief Intrusive node for the singly linked list.
 * @note Internal to the library; users should not manipulate nodes directly.
 */
struct Node {
    int   value;  ///< Stored integer value.
    Node* next;   ///< Next node or nullptr if tail.
};

/**
 * @brief A minimal, non-copyable singly linked list of integers.
 *
 * Ownership & Semantics:
 *   - Nodes are heap-allocated with `new` and freed with `delete`.
 *   - Copying is disabled to avoid accidental shallow copies.
 *   - Not thread-safe.
 */
class IntList {
public:

    /**
     * @brief Append a value to the end of the list.
     * @param value Integer value to append.
     * @return LIST_OK on success; LIST_ALLOCATION_FAILED if allocation fails.
     *
     * Complexity: O(1)
     */
    ListStatus append(int value);

    /**
     * @brief Remove the first element (head) from the list.
     * @param out_value If non-null, receives the removed value.
     * @return LIST_OK if an element was removed; LIST_EMPTY if the list was empty.
     *
     * Complexity: O(1)
     */
    ListStatus remove_first(int* out_value);

    /**
     * @brief Remove all nodes, leaving the list empty.
     * Complexity: O(n)
     */
    void clear();

    /// @return true if the list contains no elements.
    bool is_empty() const;

    /// @return number of elements currently in the list (non-negative).
    int size() const;

    /// @return pointer to the first node (for embedded/advanced use), or nullptr if empty.
    Node* head() const;

    /// @return pointer to the last node (for embedded/advanced use), or nullptr if empty.
    Node* tail() const;

private:
    /// Construct an empty list.
    IntList();

    /// Destructor releases all nodes.
    ~IntList();

    // Non-copyable.
    IntList(const IntList&) = delete;
    IntList& operator=(const IntList&) = delete;
	
    Node* head_;  ///< First node or nullptr.
    Node* tail_;  ///< Last node or nullptr.
    int   count_; ///< Logical element count (>= 0).
};

} // namespace intlist
