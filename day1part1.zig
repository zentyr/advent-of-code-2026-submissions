const std = @import("std");

const Point = struct {
    x: u32,
    y: u32,
};

fn pointDesc(_: void, a: Point, b: Point) bool {
    return a.x > b.x or (a.x == b.x and a.y > b.y);
}

fn part1(input: [][]const u8, allocator: std.mem.Allocator) !u32 {
    var count: std.AutoHashMap(u32, u32) = .init(allocator);
    defer count.deinit();
    for (input) |line| {
        const num = try std.fmt.parseInt(u32, line, 10);
        const occ = count.get(num) orelse 0;
        try count.put(num, occ + 1);
    }

    var points: std.ArrayList(Point) = .empty;
    defer points.deinit(allocator);
    var it = count.iterator();
    while (it.next()) |entry| {
        const point = Point{ .x = entry.value_ptr.*, .y = entry.key_ptr.* };
        try points.append(allocator, point);
    }
    std.mem.sort(Point, points.items, {}, pointDesc);
    return points.items[0].y * points.items[1].y * points.items[2].y;
}

pub fn main(init: std.process.Init) !void {
    const io = init.io;
    const gpa = init.gpa;

    var buffer: [4096]u8 = undefined;
    var stdin_reader = std.Io.File.stdin().reader(io, &buffer);
    const stdin = &stdin_reader.interface;

    var stdout_writer = std.Io.File.stdout().writer(io, &.{});
    const stdout = &stdout_writer.interface;

    var input: std.ArrayList([]const u8) = .empty;
    defer input.deinit(gpa);
    while (stdin.takeDelimiter('\n') catch null) |line| {
        const copy = try gpa.dupe(u8, line);
        try input.append(gpa, copy);
    }
    defer {
        for (input.items) |line| gpa.free(line);
    }

    try stdout.print("{d}\n", .{ try part1(input.items, gpa) });
}
