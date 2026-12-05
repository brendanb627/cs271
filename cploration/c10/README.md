## ASSEMBLY to HACK COMPILER
### By Brendan Bessman
This compiler will read a `file_name.asm` file and output a hack file named `file_name.asm.hack`. 

### Usage
main.c is the driver program. To compile a file, write:
```j
.\main file_name.asm
```
The output will be in the same subfolder as the original file so for example:
```powershell
.\main \asm\Add.asm
```
The new file will be located at `.\asm\Add.asm.hack`

### Requirements
Input file must be assembly code
Cannot compile multiple files in one run
