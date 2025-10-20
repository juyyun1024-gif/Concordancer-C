# Concordancer — C Implementation

University of Minnesota – Advanced Programming Principles (Spring 2025)
Author: Justin Yun

## Overview

This project is a C implementation of a concordancer, a tool that processes text files and produces an alphabetical list of all significant words along with the positions where they occur. It demonstrates fundamental C programming concepts including file I/O, text parsing, dynamic memory management, and data structures.

## Theory

A concordancer reads a text, tokenizes it into words, normalizes them, and records their occurrences. This process is widely used in linguistics, natural language processing, and information retrieval.
The project uses standard C constructs such as arrays, linked lists, and structs to represent words and their occurrence data efficiently.

## Compilation and execution use the GNU C Compiler (gcc):

gcc -o concordancer main.c
./concordancer input.txt

## Implementation Structure

Tokenizer – Reads the input text and splits it into words based on whitespace and punctuation.

Data Structures – Stores each unique word along with a list of line numbers or positions where it appears.

Main Logic – Controls file reading, token processing, concordance construction, and output formatting.

The program processes the text line by line, storing each word and updating its occurrence list as it appears.
