# LARP - Learning And Runtime Platform

It's another LLM Training and Inference Application. However, this time it's written by hand by me using C++ 26!

## Rules and goals

I don't understand how LLMs work. I know the theory, all the buzzwords, and that it's a bunch of matrix math at it's core. I created an accelerator for my graduate SoC design class, but I find myself lost when it comes to the lower level details and I think that's a problem. It really bothers me. Every explanation I've seen online I struggle to get at an intuitive level, and I end up blabbering buzzwords.

To fix this, I'm writing my own engine so I actually understand it intimately. I want to be able to tell people what every single part does and what the math actually means.

To make sure I make the most of this. 

-No LLM use for writing code, except for the GUI.
-LLMs will be used extensively to help me understand what the hell I need to write and how the hell everything works, because this stuff is complicated. 😭😭😭
-The goal is to come out of this project with a solid idea of how everything works, at more than just a theoretical level.
-I must write out my whole journey on this readme, much like EmooBoy, no AI writing explanations for me here though!

## Tensors, GGUFs, and Mathematical Operations

### Tensor Basics

Starting out, I know that we need a BUNCH of vector operations. LLMs use tensors, which are basically just muti-dimensional matrices. In code, these are flattened to simple vectors, but we need to include the information to reconstruct it. That information includes
wai
- Where the data actually starts (buffer / offset)
- What data type the data in the tensor is (F32, F16, Q8_0, etc)
- The shape of the tensor (How many rows, the length of each row, extra dimensions for heads and batches)
- Row stride, how far things are from each other. 

### GGUF Basics

A GGUF is a formatting for LLM's. This is what llama.cpp uses, so I figured it would be a good start. It's kinda a pain in the ass to decode, but it's better than the alternatives from my very basic search. 

A GGUF contains roughly, 
- Header
- Metadata
- Tensor Info
- (Some Padding)
- The Tensor Data, one after another, with zero padding

### Writing GGUF.h and .cpp

First step is writing our data loader. 

There are a couple things the loader needs to do:
- Load in the header data, fortunately this is almost always 24 bytes, easy.
- Load all the metadata into a vector, then parse it.
- Load all the tensor information into a vector, then parse it.
- Skip the padding
- Load all the tensor data into a singular vector.

My plan is to create a class in GGUF.h, it will load in the header data into a struct called header, it will contain functions to parse the raw metadata and load it into a struct called metadata, and do the same for the tensor info and tensor data.

To test this, we will use both a gemma and a qwen model. 

Geniunely this is gonna take forver. It's nowhere near as intuitive as I thought.

### Math Operations Needed.

## Inference Flow and DevLog

## Data Scraper

## Training Flow and DevLog

## Supporting more GGUF formats

## Optimizations (Using SIMD and GPU)
