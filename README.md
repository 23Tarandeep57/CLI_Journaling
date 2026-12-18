# Actively under work
1 - jrnl -> date, time, title, mood, body ...
2 - Encryption
3 - compression
4 - for opening a journal we use the decryption key

# Progress 
For now my plan for compression is using huffman tree, I can store the encoding in the compressed file itself. Structure will be of the following form:
1. Firstly 4 btyes - Number of bytes encoding is taking.
2. we can consider bytes are as pairs - each pair will contain character and corresponding encoding of it. 
3. Then our compressed journal.

##
Huffman encoding is done ^_^ can't lie I had to take lot of implementation references from geeksforgeeks. although code was in C++ on site, simply writing it in C gave me issues too. cuz me dumb.

##
intial stiching is done, now `./jnrl new` creates a new entry for journal and creates a `.jrnl` file. `./jrnl list` lists all the `.jrnl` files.

## 
For next step, I'll be eradicating the hardcoded file paths and move to XDG file convention.

### I am using goto in the this project quite a lot %)
<p align="center">
  <img src="gotomeme.webp" alt="My goto Meme (Yes pun here IS intended)" width="300">
</p>

# Vision of final application
| commands | funcationality | 
| --- | --- |
|jrnl new | create a journal entry |
|jrnl list | list of journal entries|
|jrnl read <id> | Read an entry in the terminal|
|jrnl edit <id> |Modify an existing entry|
|jrnl delete <id>|Delete an entry|
|jrnl search <word>|Search journal contents|

## My own Binary file format (.jrnl file)
- __Magic Number__ Identifies jrnl file format
- __flags__ compression and encryption modes
- __payload lenghts__
- __encoded data__ Metadata, Huffman table and journal bodyVariable
- __Authentication__ checksum thingy to check for data corruptions

## optional background daemon
- Detecting journal file changes
- Keeping the journal index synchronized
- Automatically processing imported entries

(I'm thinking of keeping it optional things should work without it too)

## storage and crash recovery thingy 
- handling atomicity of changes
- handling concurrent writes

## I'll be following XDG file convention

`~/.config/jrnl/config.ini` 
Sample configs: 

[general]
editor = nvim
date_format = %Y-%m-%d
compression = true
encryption = true

[backup]
enabled = true
retain = 10

[journal]
template = default

entries saved, custom templates can be accessed through `~/.local/share/jrnl/`

## Maybe thingys

- Some basic indexing mechanism (can use sqlite but why should I when I can create my own *evil laaugh*)
- basic search or filtering tool (gotta put information retrieval course to some gud use ^_^ )
- version controling (I have zero idea how it is done ideally and I don't wanna blow up your SSDs)
- TUI version of it
