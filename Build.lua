local Prefix = "arm-none-eabi-"
local CCompiler = Prefix .. "cc"
local Assembler = Prefix .. "as"
local Linker = Prefix .. "ld"

local CFiles = {
	"Kernel/Start.c",
}

local AssemblyFiles = {
	"Kernel/Start.s",
}

local function Fail(Message)
	io.stderr:write(Message .. "\n")
	os.exit(1)
end

local function Run(Command)
	local Pipe = io.popen(Command, "r")
	assert(Pipe)

	local Result = Pipe:read("*a")
	local Success, Reason, Code = Pipe:close()

	io.write(Result)

	if Success ~= true and Success ~= 0 then
		os.exit(1)
	end

	return Result
end

Run("arm-none-eabi-as -march=armv7-a -mcpu=cortex-a15 Kernel/Start.s -o Build/Start.s.o")
Run("arm-none-eabi-gcc -ffreestanding -Wall -Wextra -Werror -c Kernel/Main.c -o Build/Main.c.o")
Run("arm-none-eabi-ld -T Linker.ld Build/Start.s.o Build/Main.c.o -o Linuxium.elf")
Run("qemu-system-arm -M virt -nographic -kernel Linuxium.elf")
