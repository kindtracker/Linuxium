local Prefix = "arm-none-eabi-"
local CFlags =
	"-O0 -g -marm -march=armv7-a -ffreestanding -fno-builtin -nostdlib -nostdinc -Wall -Wextra -I. -ILibc -IKernel/Libc -Wno-unused-function"
local LDFlags = "-march=armv7-a"

local CCompiler = Prefix .. "cc"
local Assembler = Prefix .. "as"
local Linker = Prefix .. "ld"

local CFiles = {
	"Kernel/Main.c",
	"Kernel/Graphics/FrameBuffer.c",
	"Kernel/Graphics/Font.c",
	"Kernel/Terminal/Terminal.c",
	"Kernel/MemoryManagent/pMemory.c",
	"Kernel/Interrupts/Interrupts.c",
	"Kernel/Panic/Panic.c",
	"Kernel/Input/Keyboard.c",
	"Kernel/Libc/stdio.c",
	"Libc/stdio.c",
	"Libc/string.c",
	"Drivers/Uart.c",
	"Drivers/RamFb.c",
	"Drivers/Cfg.c",
	"Drivers/Gic.c",
	"Drivers/VirtIo.c",
}

local AssemblyFiles = {
	"Kernel/Boot/Start.s",
	"Kernel/Helpers/CaptureContext.s",
	"Kernel/Interrupts/Handlers.s",
	"Kernel/Interrupts/Vectors.s",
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
	Run("arm-none-eabi-gcc %s -c %s -o %s", CFlags, CFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
end

for _, AssemblyFile in ipairs(AssemblyFiles) do
	local ObjectFile = "Build/" .. AssemblyFile .. ".o"
	local Folder = AssemblyFile:match("(.+)/[^/]+$")

	Run("mkdir -p Build/%s", Folder)
	Run("arm-none-eabi-as %s %s -o %s", LDFlags, AssemblyFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
end

ObjectFiles = table.concat(ObjectFiles, " ")

Run("arm-none-eabi-gcc -nostdlib -march=armv7-a -T Linker.ld %s -lgcc -o Linuxium.elf", ObjectFiles)
Run(
	"qemu-system-arm -M virt -device ramfb -device virtio-mouse-device -device virtio-keyboard-device -kernel Linuxium.elf"
)
