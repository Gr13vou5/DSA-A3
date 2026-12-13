SHELL := /bin/bash
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O1 -g -Wall -Wextra -pedantic
INCLUDES := -I. -Itests
BUILD_DIR := .build
SRCS := WeightedGraph.cpp BKMove.cpp
.DEFAULT_GOAL := help
.PHONY: help q1 q2 q3 q4 q5 q6 all demo check-rules clean

help:
	@echo 'BKMove — Assignment 3: Smart Bus Journey Planner'
	@echo '  make q1            Q1 Linear Probing Hash Table (8 cases)'
	@echo '  make q2            Q2 Graph Representation (8 cases)'
	@echo '  make q3            Q3 BFS / path reconstruction (8 cases)'
	@echo '  make q4            Q4 Dijkstra / one-to-all (8 cases)'
	@echo '  make q5            Q5 BKMove Journey Planner (10 cases)'
	@echo '  make q6            Q6 Limited Transfers (13 cases)'
	@echo '  make q6 TEST=5     Run only Q6 public case 5'
	@echo '  make all           Run all 55 named public cases'
	@echo '  make demo          Compile demonstration program'
	@echo '  make check-rules   Basic source-rule feedback'
	@echo '  make clean         Remove build files'

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

check-rules:
	@bash tests/check_source_rules.sh

q1: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) tests/q1/test_q1.cpp -o $(BUILD_DIR)/q1
	@$(BUILD_DIR)/q1 $(TEST)
q2: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) WeightedGraph.cpp tests/q2/test_q2.cpp -o $(BUILD_DIR)/q2
	@$(BUILD_DIR)/q2 $(TEST)
q3: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) WeightedGraph.cpp tests/q3/test_q3.cpp -o $(BUILD_DIR)/q3
	@$(BUILD_DIR)/q3 $(TEST)
q4: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) WeightedGraph.cpp tests/q4/test_q4.cpp -o $(BUILD_DIR)/q4
	@$(BUILD_DIR)/q4 $(TEST)
q5: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) tests/q5/test_q5.cpp -o $(BUILD_DIR)/q5
	@$(BUILD_DIR)/q5 $(TEST)
q6: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) tests/q6/test_q6.cpp -o $(BUILD_DIR)/q6
	@$(BUILD_DIR)/q6 $(TEST)
all: q1 q2 q3 q4 q5 q6
	@echo 'All 55 public cases passed.'
demo: check-rules | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) main.cpp -o $(BUILD_DIR)/demo
clean:
	@rm -rf $(BUILD_DIR)
