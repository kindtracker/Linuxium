local Prefix = "arm-none-eabi-"
local CCompiler = Prefix .. "cc"
local Assembler = Prefix .. "as"
local Linker = Prefix .. "ld"

local CFiles = {
	"Kernel/Main.c",
}

local AssemblyFiles = {
	"Kernel/Start.s",
}

local function Fail(Message)
	io.stderr:write(Message .. "\n")
	os.exit(1)
end

local function Run(Command, ...)
	Command = string.format(Command, ...)
	local Success = os.execute(Command)

	if Success ~= true and Success ~= 0 then
		os.exit(1)
	end
end

local ObjectFiles = {}

Run("rm -rf Build")
Run("mkdir -p Build")

for _, CFile in ipairs(CFiles) do
	local ObjectFile = "Build/" .. CFile .. ".o"
	local Folder = CFile:match("(.+)/[^/]+$")

	Run("mkdir -p Build/%s", Folder)
	Run("arm-none-eabi-gcc -ffreestanding -Wall -Wextra -Werror -c %s -o %s", CFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
end

for _, AssemblyFile in ipairs(AssemblyFiles) do
	local ObjectFile = "Build/" .. AssemblyFile .. ".o"
	local Folder = AssemblyFile:match("(.+)/[^/]+$")

	Run("mkdir -p Build/%s", Folder)
	Run("arm-none-eabi-as -march=armv7-a %s -o %s", AssemblyFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
end

ObjectFiles = table.concat(ObjectFiles, " ")

Run("arm-none-eabi-ld -T Linker.ld %s -o Linuxium.elf", ObjectFiles)
Run("qemu-system-arm -M virt -nographic -kernel Linuxium.elf")
