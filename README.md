# Welcome to My Ls
***

## Task
The challenge is to create a command-line utility that mimics the behavior of the Unix `ls` command, which lists directory contents. This utility enhances the standard `ls` by offering options to sort files by name or modification time and to include hidden files in the output.

## Description
This project is implemented in C and utilizes data structures (linked lists), system calls, and file handling to manage and display file information. Key features include:
- Sorting files alphabetically or by last modification time.
- Optional display of hidden files.
- Memory management to handle dynamic data structures.

The utility handles command-line arguments to sort and filter the output, making it versatile for various user needs.

## Installation
To install and compile the project, follow these steps:
1. Clone the repository to your local machine.
2. Navigate to the project directory.
3. Use the `make` command to compile the sources. This requires a Makefile which should be set up to compile the project with `gcc` or another C compiler.

## Usage
To use the utility, run the compiled executable from the command line with optional flags. Here are some examples of how to use it:
./my_ls                # List files in the current directory sorted alphabetically
./my_ls -a             # List all files including hidden files
./my_ls -t             # List files sorted by modification time
./my_ls -ta            # List all files sorted by modification time

The utility can handle multiple directories at once and format the output for clarity when more than one directory is specified.

### The Core Team
Alessandro

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
