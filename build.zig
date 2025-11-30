const zcc = @import("compile_commands");

const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});

    const exe = b.addExecutable(.{ .name = "TaskSweep", .target = target });

    var targets = std.ArrayList(*std.Build.Step.Compile).init(b.allocator);
    targets.append(exe) catch @panic("OOM");

    exe.addCSourceFile(.{ .file = b.path("src/main.cpp"), .flags = &[_][]const u8{"-std=c++20"}, .language = .cpp });

    zcc.createStep(b, "cdb", targets.toOwnedSlice() catch @panic("OOM"));

    exe.linkLibCpp();

    b.installArtifact(exe);
}
