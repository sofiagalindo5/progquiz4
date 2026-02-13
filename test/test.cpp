// Note - the autograder expects this exact include for your catch code! If you use the manual catch compilation method, be sure you put this include back before submitting.
#include <catch2/catch_test_macros.hpp>

#include "GatorBST.h" 

#include <string>
#include <vector>

using namespace std;

/*
	Name: Sofia Galindo
	UFID: 97453336
*/



// the syntax for defining a test is below. It is important for the name to be unique, but you can group multiple tests with [tags]. A test can have [multiple][tags] using that syntax.
TEST_CASE("Testing Height", "[flag]"){
	// instantiate any class members that you need to test here
	GatorBST tree; 


	SECTION("height is 0") {
		REQUIRE(tree.height() == 0);
	};

	SECTION("height is 1') {
		tree.insert(1, "ana"); 
		REQUIRE(tree.height() == 0);
	};

	SECTION("height is 3, right heavy tree') {
		tree.insert(1, "ana");
		tree.insert(2, "bob"); 
		tree.insert(3, "cait"); 
		REQUIRE(tree.height() == 0);
	}; 

	SECTION("balanced 3node tree height is 2") {
        REQUIRE(tree.Insert(2, "bob") == true);
        REQUIRE(tree.Insert(1, "ana") == true);
        REQUIRE(tree.Insert(3, "cait") == true);
        REQUIRE(tree.Height() == 2);
    }; 

	SECTION("duplicate UFID insert fails and height unchanged") {
        REQUIRE(tree.Insert(10, "first") == true);
        REQUIRE(tree.Height() == 1);

        REQUIRE(tree.Insert(10, "duplicate") == false); // should fail
        REQUIRE(tree.Height() == 1);                    
    };

	 SECTION("Remove non-existent UFID returns false (even when tree not empty)") {
        REQUIRE(tree.Insert(10, "bob") == true);
        REQUIRE(tree.Insert(5, "cait") == true);
        REQUIRE(tree.Remove(99999999) == false);        // 5th incorrect/invalid case
    }; 

	


	// all REQUIRE blocks must evaluate to true for the whole test to pass
	REQUIRE(true); // also fix me!
}



TEST_CASE("Invalid operations", "[invalid]") {
    GatorBST tree;

    SECTION("1) SearchID on empty tree -> nullopt") {
        REQUIRE(tree.SearchID(11111111).has_value() == false);
    }

    SECTION("2) SearchName on empty tree -> empty vector") {
        vector<int> ids = tree.SearchName("nobody");
        REQUIRE(ids.empty() == true);
    }

    SECTION("3) Remove on empty tree -> false") {
        REQUIRE(tree.Remove(22222222) == false);
    }

    SECTION("4) Duplicate UFID insert should fail") {
        REQUIRE(tree.Insert(33333333, "ana") == true);
        REQUIRE(tree.Insert(33333333, "ana2") == false);
    }

    SECTION("5) Remove non-existent UFID from non-empty tree -> false") {
        REQUIRE(tree.Insert(44444444, "bob") == true);
        REQUIRE(tree.Remove(55555555) == false);
    }
}

TEST_CASE("Insert + four rotation", "[rotations]") {
    
    SECTION("30, 20, 1") {
        GatorBST tree;
        REQUIRE(tree.Insert(30, "a") == true);
        REQUIRE(tree.Insert(20, "b") == true);
        REQUIRE(tree.Insert(10, "c") == true);

        vector<Node*> pre = tree.TraversePreorder();
        REQUIRE(pre.empty() == false);
        REQUIRE(pre[0]->ufid == 20);

        vector<Node*> in = tree.TraverseInorder();
        REQUIRE(in.empty() == false);
        REQUIRE(in[0]->ufid == 10);
        REQUIRE(in[1]->ufid == 20);
        REQUIRE(in[2]->ufid == 30);
    }

    SECTION("10, 20, 30") {
        GatorBST tree;
        REQUIRE(tree.Insert(10, "a") == true);
        REQUIRE(tree.Insert(20, "b") == true);
        REQUIRE(tree.Insert(30, "c") == true);

        vector<Node*> pre = tree.TraversePreorder();
        REQUIRE(pre.empty() == false);
        REQUIRE(pre[0]->ufid == 20);

        vector<Node*> in = tree.TraverseInorder();
        REQUIRE(in.empty() == false);
        REQUIRE(in[0]->ufid == 10);
        REQUIRE(in[1]->ufid == 20);
        REQUIRE(in[2]->ufid == 30);
    }

    SECTION("30, 10, 20") {
        GatorBST tree;
        REQUIRE(tree.Insert(30, "a") == true);
        REQUIRE(tree.Insert(10, "b") == true);
        REQUIRE(tree.Insert(20, "c") == true);

        vector<Node*> pre = tree.TraversePreorder();
        REQUIRE(pre.empty() == false);
        REQUIRE(pre[0]->ufid == 20);

        vector<Node*> in = tree.TraverseInorder();
        REQUIRE(in.empty() == false);
        REQUIRE(in[0]->ufid == 10);
        REQUIRE(in[1]->ufid == 20);
        REQUIRE(in[2]->ufid == 30);
    }

    SECTION("10, 30, 20") {
        GatorBST tree;
        REQUIRE(tree.Insert(10, "a") == true);
        REQUIRE(tree.Insert(30, "b") == true);
        REQUIRE(tree.Insert(20, "c") == true);

        vector<Node*> pre = tree.TraversePreorder();
        REQUIRE(pre.empty() == false);
        REQUIRE(pre[0]->ufid == 20);

        vector<Node*> in = tree.TraverseInorder();
        REQUIRE(in.empty() == false);
        REQUIRE(in[0]->ufid == 10);
        REQUIRE(in[1]->ufid == 20);
        REQUIRE(in[2]->ufid == 30);
    }
}

TEST_CASE("Insert 100, remove 10, check inorder", '[remove]") {
    GatorBST tree;

    // Insert UFIDs 1..100
    for (int i = 1; i <= 100; i++) {
        REQUIRE(tree.Insert(i, "name" + to_string(i)) == true);
    }

    // Remove 10 
    int removedArr[10] = {7, 14, 23, 31, 42, 56, 63, 78, 89, 97};
    for (int k = 0; k < 10; k++) {
        REQUIRE(tree.Remove(removedArr[k]) == true);
    }

   
    vector<Node*> in = tree.TraverseInorder();

   
    REQUIRE(in.empty() == false);

    int expected = 1;
    int idx = 0;

    while (expected <= 100) {
        // skip removed expected values
        bool isRemoved = false;
        for (int k = 0; k < 10; k++) {
            if (removedArr[k] == expected) {
                isRemoved = true;
                break;
            }
        }
        if (isRemoved) {
            expected++;
            continue;
        }

       
        REQUIRE(in[idx] != nullptr);
        REQUIRE(in[idx]->ufid == expected);

        idx++;
        expected++;
    }

 
    REQUIRE(idx == 90);

    // Removed ones should not be found
    for (int k = 0; k < 10; k++) {
        REQUIRE(tree.SearchID(removedArr[k]).has_value() == false);
    }

    // existing ones should be found
    REQUIRE(tree.SearchID(1).has_value() == true);
    REQUIRE(tree.SearchID(100).has_value() == true);
}

// You are free to write as many tests as you want. Your credit for this
// assignment will be based on the proportion of passing tests as well as the
// number of mutants caught, so it might be a good idea to write many small,
// focused tests over a few large, potentially buggy tests...
