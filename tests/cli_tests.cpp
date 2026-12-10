#include <gtest/gtest.h>

#include "cli/cli.h"

TEST(CliTest, ParseShortArgs) {
    Cli cli;
    const char* argv[] = {
        "app", "-i", "in.bmp", "-w", "watermark.bmp", "-o", "out.bmp",
    };
    auto r = cli.ParseArgs(7, const_cast<char**>(argv));

    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r->PathToIn, "in.bmp");
    EXPECT_EQ(r->PathToWatermark, "watermark.bmp");
    EXPECT_EQ(r->PathToOut, "out.bmp");
}

TEST(CliTest, ParseLongArgs) {
    Cli cli;
    const char* argv[] = {
        "app",           "--input",  "in.bmp",  "--watermark",
        "watermark.bmp", "--output", "out.bmp",
    };
    auto r = cli.ParseArgs(7, const_cast<char**>(argv));

    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r->PathToIn, "in.bmp");
    EXPECT_EQ(r->PathToWatermark, "watermark.bmp");
    EXPECT_EQ(r->PathToOut, "out.bmp");
}

TEST(CliTest, ParseLongArgsWithEquals) {
    Cli cli;
    const char* argv[] = {
        "app",
        "--input=in.bmp",
        "--watermark=watermark.bmp",
        "--output=out.bmp",
    };
    auto r = cli.ParseArgs(4, const_cast<char**>(argv));

    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r->PathToIn, "in.bmp");
    EXPECT_EQ(r->PathToWatermark, "watermark.bmp");
    EXPECT_EQ(r->PathToOut, "out.bmp");
}

TEST(CliTest, FailsOnUnknownArg) {
    Cli cli;
    const char* argv[] = {
        "app",
        "--unknown=in.bmp",
    };
    auto r = cli.ParseArgs(2, const_cast<char**>(argv));

    EXPECT_FALSE(r.has_value());
}

TEST(CliTest, FailsOnMissingValue) {
    Cli cli;
    const char* argv[] = {
        "app",
        "-i",
    };
    auto r = cli.ParseArgs(2, const_cast<char**>(argv));

    EXPECT_FALSE(r.has_value());
}
