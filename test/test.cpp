// // Note - the autograder expects this exact include for your catch code! If you use the manual catch compilation method, be sure you put this include back before submitting.
// // Worked with Michael Krymski
// #include <catch2/catch_test_macros.hpp>
// #include <random>
// #include "GatorAVL.h"
// #include <vector>
// #include <unordered_set>
// #include <iostream>
// #include <algorithm>
// #define private public


// TEST_CASE("Height function", "[height]"){
// 	// you can also use "sections" to share setup code between tests, for example:
//     GatorAVL treeBST{};
//     //complete tree
// 	SECTION("Height Checks") {
	
// 		REQUIRE(treeBST.Height() == 0);
//         treeBST.Insert(90,"cuzzo");
// 		REQUIRE(treeBST.Height() == 1);
// 		treeBST.Insert(95,"yolo");
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Insert(45, "brozzo");
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Insert(44, "nino");
// 		REQUIRE(treeBST.Height() == 3);
// 		treeBST.Insert(46, "el primo");
// 		REQUIRE(treeBST.Height() == 3);

// 		treeBST.Insert(97, "97");
// 		REQUIRE(treeBST.Height() == 3);
// 		treeBST.Insert(94, "94");
// 		REQUIRE(treeBST.Height() == 3);
// 	};

// 	SECTION("All Right Tree ") {
//         treeBST.Insert(10,"a");

// 		treeBST.Insert(20,"b");
// 		treeBST.Insert(30,"c");
// 		treeBST.Insert(40,"d");
// 		REQUIRE(treeBST.Height() == 3);
// 		treeBST.Remove(40);
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Remove(30);
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Remove(20);
// 		REQUIRE(treeBST.Height() == 1);
// 		treeBST.Remove(10);
// 		REQUIRE(treeBST.Height() == 0);

// 	}

// 	SECTION("All Left Tree ") {
//         treeBST.Insert(40,"b");
// 		treeBST.Insert(30,"c");
// 		treeBST.Insert(20,"d");
// 		treeBST.Insert(10,"d");
// 		REQUIRE(treeBST.Height() == 3);
// 		treeBST.Remove(10);
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Remove(20);
// 		REQUIRE(treeBST.Height() == 2);
// 		treeBST.Remove(30);
// 		REQUIRE(treeBST.Height() == 1);
// 		treeBST.Remove(40);
// 		REQUIRE(treeBST.Height() == 0);
// 	}
// 	// each section runs the setup code independently to ensure that they don't affect each other
// }


// // Searches for name. Since multiple UFID's can share the same name, returns a vector with all matching ID's in ascending order.
// // If none are found, the returned vector will be empty.
// //   vector<int> SearchName(const string &name);

// TEST_CASE("Search name") {
// 	GatorAVL treeBST{};
// 	std::vector<int> cuzzo;
// 	for(int i = 0; i < 100; i ++) {
// 		std::string x = "miguel Link";
// 		cuzzo.reserve(100);
// 		cuzzo.push_back(i);
// 		treeBST.Insert(i,x);
// 	}
// 	SECTION("searching for random numbers") {
// 		REQUIRE(cuzzo == treeBST.SearchName("miguel Link"));
// 		treeBST.Remove(90);
// 		REQUIRE(cuzzo != treeBST.SearchName("miguel Link"));
// 		treeBST.Insert(90, "miguel Link");
// 		REQUIRE(cuzzo == treeBST.SearchName("miguel Link"));
// 		treeBST.Insert(101, "TheLoganDapp");
// 		REQUIRE(treeBST.SearchName("TheLoganDapp").size() == 1);
// 		treeBST.Remove(101);
// 		REQUIRE(treeBST.SearchName("TheLoganDapp").empty());
// 		REQUIRE(treeBST.SearchName("Tavienne and Callie my wonderful Discrete TAs").empty());
// 	}
// }
// TEST_CASE("Search ID", "[searchid]")
// {
// 	GatorAVL tree{};

// 	tree.Insert(1, "Student One");
// 	tree.Insert(2, "Student Two");
// 	tree.Insert(3, "Student Three");
// 	tree.Insert(102, "Student Four");
// 	tree.Insert(205, "Student Five");

// 	std::vector<int> cuzzo{1, 2, 3, 102, 205};
// 	std::vector<std::string> names{"Student One", "Student Two", "Student Three", "Student Four", "Student Five"};

// 	auto x = [](std::shared_ptr<Node> node, const std::string &name = "") -> bool
// 	{
// 		return node != nullptr && node->name == name;
// 	};

// 	SECTION("Check for existing IDs")
// 	{
// 		for (size_t i = 0; i < cuzzo.size(); i++)
// 		{
// 			REQUIRE(x(tree.SearchID(cuzzo[i]), names[i]));
// 		}
// 	}

// 	SECTION("Check for existing and nonexisting IDs")
// 	{
// 		REQUIRE(!x(tree.SearchID(6)));
// 		REQUIRE(!x(tree.SearchID(103)));
// 		tree.Remove(102);
// 		REQUIRE(!x(tree.SearchID(102)));
// 	}
// }


// // //Michaels
// TEST_CASE("All traversals", "[traversal][preorder][inorder][postorder]")
// {
// 	GatorAVL tree{};

// 	tree.Insert(3, "Student One");
// 	tree.Insert(1, "Student Two");
// 	tree.Insert(2, "Student Three");
// 	tree.Insert(5, "Student Four");
// 	tree.Insert(4, "Student Five");
// 	tree.Insert(7, "Student Six");
// 	tree.Insert(8, "Student Seven");

// 	auto x = [](std::shared_ptr<Node> node, int id) -> bool
// 	{
// 		return node != nullptr && node->ufid == id;
// 	};

// 	SECTION("Preorder traversal")
// 	{
// 		std::vector<std::shared_ptr<Node>> preorder = tree.TraversePreorder();
// 		std::vector<int> expectedPreorder = {4, 2, 1, 3, 7, 5, 8};
// 		REQUIRE(preorder.size() == expectedPreorder.size());

// 		for (size_t i = 0; i < expectedPreorder.size(); i++)
// 		{
// 			REQUIRE(x(preorder[i], expectedPreorder[i]));
// 		}
// 	}

// 	SECTION("Inorder traversal")
// 	{
// 		std::vector<std::shared_ptr<Node>> inorder = tree.TraverseInorder();
// 		std::vector<int> expectedInorder = {1, 2, 3, 4, 5, 7, 8};
// 		REQUIRE(inorder.size() == expectedInorder.size());

// 		for (size_t i = 0; i < expectedInorder.size(); i++)
// 		{
// 			REQUIRE(x(inorder[i], expectedInorder[i]));
// 		}
// 	}

// 	SECTION("Postorder traversal")
// 	{
// 		std::vector<std::shared_ptr<Node>> postorder = tree.TraversePostorder();
// 		std::vector<int> expectedPostorder = {1, 3, 2, 5, 8, 7, 4};
// 		REQUIRE(postorder.size() == expectedPostorder.size());

// 		for (size_t i = 0; i < expectedPostorder.size(); i++)
// 		{
// 			REQUIRE(x(postorder[i], expectedPostorder[i]));
// 		}
// 	}
// }

 

// //practice rotations cuz they are only 3! or 6 ways to insert into a tree.
// /// Thus there are only 5 different variations of 1,2,3
// TEST_CASE("Insert command and 4 rotational test cases") { 
//     GatorAVL tree{}; 
//     SECTION("LL Rotation") { //rotateRight
//         tree.Insert(3, "3"); 
//         tree.Insert(2, "2"); 
//         tree.Insert(1, "1"); 
//         std::vector<std::shared_ptr<Node>> cuzzo = tree.TraverseInorder(); 
//         REQUIRE(cuzzo[0]->ufid == 1); 
//         REQUIRE(cuzzo[1]->ufid == 2); 
//         REQUIRE(cuzzo[2]->ufid == 3); 
 
//     }; 
//     SECTION("RR Rotation") { //rotateLeft
//         tree.Insert(1, "1"); 
//         tree.Insert(2, "2"); 
//         tree.Insert(3, "3"); 
//         std::vector<std::shared_ptr<Node>> cuzzo = tree.TraversePreorder(); 
//         REQUIRE(cuzzo[0]->ufid == 2); 
//         REQUIRE(cuzzo[1]->ufid == 1); 
//         REQUIRE(cuzzo[2]->ufid == 3); 
//     }; 
//     SECTION("LR Rotation") { 
//         tree.Insert(3, "3"); 
//         tree.Insert(1, "1"); 
//         tree.Insert(2, "2"); 

//         std::vector<std::shared_ptr<Node>> cuzzo = tree.TraversePreorder(); 
//         REQUIRE(cuzzo[0]->ufid == 2); 
//         REQUIRE(cuzzo[1]->ufid == 1); 
//         REQUIRE(cuzzo[2]->ufid == 3); 
//     }; 
//     SECTION("RL Rotation") { 
//         tree.Insert(1, "1"); 
//         tree.Insert(3, "3"); 
//         tree.Insert(2, "2"); 
 
//         std::vector<std::shared_ptr<Node>> cuzzo = tree.TraversePreorder(); 
//         REQUIRE(cuzzo[0]->ufid == 2); 
//         REQUIRE(cuzzo[1]->ufid == 1); 
//         REQUIRE(cuzzo[2]->ufid == 3); 
//     }; 
// } 
 
// TEST_CASE("100 nodes") { 
// 	GatorAVL tree{}; 
// 	for(int i = 0; i < 100; i ++) { 
// 		tree.Insert( i,std::to_string(i)); 
// 	} 
// 	for(int i = 0; i < 10; i ++) { 
// 		std::mt19937 rng(std::chrono::system_clock::now().time_since_epoch().count()); 
// 		std::uniform_int_distribution<int> range (0,99); 
// 		int x = range(rng); 
// 		tree.Remove(x); 
// 	} 
// 	std::vector <std::shared_ptr<Node>> brozzo = tree.TraverseInorder(); 
// 	for(size_t i = 1; i < brozzo.size(); i ++) { 
// 		REQUIRE(brozzo[i-1]->ufid < brozzo[i]->ufid); 
// 	} 
// 	REQUIRE(brozzo.size() == 90); 
// }


// TEST_CASE("Unsuccessful insertion removal") {
//     GatorAVL tree;
//     for(int i = 0; i < 100; i++) {
//         REQUIRE(tree.Insert(i, "brozzo" + std::to_string(i)) == true);
//     }
//     SECTION("Insert duplicate UFID") {
        
//         for(int i = 0; i < 100; i++) {
//             REQUIRE(tree.Insert(i, "yolo" + std::to_string(i)) == false);
//         }
//     }

//     SECTION("Remove non-existing UFID") {
//         for(int i = 100; i < 110; i++) {
//             if(i < 100) {
//                 REQUIRE(tree.Remove(i) == true);
//             } else {
//                  REQUIRE(tree.Remove(i) == false);
//             }
//         }
//     }
// }

// TEST_CASE("Height is levelcount") {
//     GatorAVL tree;
//     tree.Insert(5, "A");
//     tree.Insert(3, "A");
//     tree.Insert(7, "A");
//     tree.Insert(2, "A");
//     tree.Insert(4, "A");
//     tree.Insert(6, "A");
//     tree.Insert(8, "A");
//     tree.Insert(1, "A");
//     REQUIRE(tree.Height() == 4);
// }