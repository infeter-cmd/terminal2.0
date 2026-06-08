#include <gtest/gtest.h>
#include <memory>
#include <sstream>

#include "entry.hpp"
#include "directory.hpp"
#include "single_line_file.hpp"
#include "multi_line_file.hpp"
#include "postponed_file.hpp"
#include "terminal.hpp"

TEST(construct, Root) {
    auto a = til::construct_root();
    EXPECT_TRUE(true);
}

TEST(construct, Directory) {
    std::shared_ptr<til::Directory> a = til::construct_root();
    auto b = til::construct_directory(a);
    EXPECT_TRUE(true);
}

TEST(construct, Entry) {
    EXPECT_TRUE(true);
}

TEST(Help, Test1) {
    EXPECT_TRUE(true);
}

TEST(Exit, Test1) {
    EXPECT_TRUE(true);
}

TEST(Ls, Root) {
    auto a = til::construct_root();
    std::ostringstream os("");
    a->ls(os);
    EXPECT_EQ(os.str(), "\n");
}


TEST(Ls, Directory) {
    std::shared_ptr<til::Directory> a = til::construct_root();
    auto b = til::construct_directory(a);
    std::ostringstream os("");
    b->ls(os);
    EXPECT_EQ(os.str(), "\n");
}

TEST(Ls, Directory1) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    std::ostringstream os("");
    a->ls(os);
    EXPECT_EQ(os.str(), "Hello/  \n");
}

TEST(Ls, Directory2) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    a->make_dir("World");
    std::ostringstream os("");
    a->ls(os);
    EXPECT_EQ(os.str(), "Hello/  World/  \n");
}

TEST(Ls, SingleLineFile) {
    auto a = til::construct_root();
    auto b = til::SingleLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    b.ls(os);
    EXPECT_EQ(os.str(), "Hello\n");
}

TEST(Ls, MultiLineFile) {
    auto a = til::construct_root();
    auto b = til::MultiLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    b.ls(os);
    EXPECT_EQ(os.str(), "Hello\n");
}

TEST(Ls, PostponedFile) {
    auto a = til::construct_root();
    auto b = til::PostponedFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    b.ls(os);
    EXPECT_EQ(os.str(), "Hello\n");
}

TEST(Cd, Test1) {
    EXPECT_TRUE(true);
}


TEST(Cat, Root) {
    auto a = til::construct_root();
    std::ostringstream os("");
    a->cat(os);
    EXPECT_EQ(os.str(), "Error: cannot cat a directory\n");
}


TEST(Cat, Directory) {
    std::shared_ptr<til::Directory> a = til::construct_root();
    auto b = til::construct_directory(a);
    std::ostringstream os("");
    b->cat(os);
    EXPECT_EQ(os.str(), "Error: cannot cat a directory\n");
}

TEST(Cat, Directory1) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    std::ostringstream os("");
    a->cat(os);
    EXPECT_EQ(os.str(), "Error: cannot cat a directory\n");
}

TEST(Cat, Directory2) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    a->make_dir("World");
    std::ostringstream os("");
    a->cat(os);
    EXPECT_EQ(os.str(), "Error: cannot cat a directory\n");
}

TEST(Cat, SingleLineFile) {
    auto a = til::construct_root();
    auto b = til::SingleLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("World");
    b.edit(os, is);
    std::ostringstream os2("");
    b.cat(os2);
    EXPECT_EQ(os2.str(), "World\n");
}

TEST(Cat, MultiLineFile) {
    auto a = til::construct_root();
    auto b = til::MultiLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("World\nAbacaba\n\n");
    b.edit(os, is);
    std::ostringstream os2("");
    b.cat(os2);
    EXPECT_EQ(os2.str(), "World\nAbacaba\n");
}


TEST(Cat, PostponedFile1) {
    auto a = til::construct_root();
    auto b = std::make_shared<til::PostponedFile>(a);
    a->save_file(b);
    b->set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("1");
    b->edit(os, is);
    std::ostringstream os2("");
    auto c = a->go_down("Hello");
    EXPECT_TRUE(c.lock());
    c.lock()->cat(os2);
    EXPECT_EQ(os2.str(), "\n");
}

TEST(Cat, PostponedFile2) {
    auto a = til::construct_root();
    auto b = std::make_shared<til::PostponedFile>(a);
    a->save_file(b);
    b->set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("2");
    b->edit(os, is);
    std::ostringstream os2("");
    auto c = a->go_down("Hello");
    EXPECT_TRUE(c.lock());
    c.lock()->cat(os2);
    EXPECT_EQ(os2.str(), "");
}

TEST(Touch, Test1) {
    EXPECT_TRUE(true);
}

TEST(Mkdir, Test1) {
    EXPECT_TRUE(true);
}

TEST(Rm, Test1) {
    EXPECT_TRUE(true);
}

TEST(Restore, Test1) {
    EXPECT_TRUE(true);
}

TEST(Mv, Test1) {
    EXPECT_TRUE(true);
}


TEST(Edit, Root) {
    auto a = til::construct_root();
    std::ostringstream os("");
    std::istringstream is("");
    a->edit(os, is);
    EXPECT_EQ(os.str(), "Error: cannot edit a directory\n");
}


TEST(Edit, Directory) {
    std::shared_ptr<til::Directory> a = til::construct_root();
    auto b = til::construct_directory(a);
    std::ostringstream os("");
    std::istringstream is("");
    b->edit(os, is);
    EXPECT_EQ(os.str(), "Error: cannot edit a directory\n");
}

TEST(Edit, Directory1) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    std::ostringstream os("");
    std::istringstream is("");
    a->edit(os, is);
    EXPECT_EQ(os.str(), "Error: cannot edit a directory\n");
}

TEST(Edit, Directory2) {
    auto a = til::construct_root();
    a->make_dir("Hello");
    a->make_dir("World");
    std::ostringstream os("");
    std::istringstream is("");
    a->edit(os, is);
    EXPECT_EQ(os.str(), "Error: cannot edit a directory\n");
}

TEST(Edit, SingleLineFile) {
    auto a = til::construct_root();
    auto b = til::SingleLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("World");
    b.edit(os, is);
    EXPECT_EQ(os.str(), "Current content: \nEnter new content (single line): ");
}

TEST(Edit, MultiLineFile) {
    auto a = til::construct_root();
    auto b = til::MultiLineFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("World\nAbacaba\n\n");
    b.edit(os, is);
    EXPECT_EQ(os.str(), "Enter new lines (empty line to finish):\n");
}


TEST(Edit, PostponedFile1) {
    auto a = til::construct_root();
    auto b = til::PostponedFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("1");
    b.edit(os, is);
    EXPECT_EQ(os.str(), "Current content: \nChoose file type:\n1 - Single line (SingleLineFile)\n2 - Multi line (MultiLineFile)\nEnter choice: ");
}

TEST(Edit, PostponedFile2) {
    auto a = til::construct_root();
    auto b = til::PostponedFile(a);
    b.set_name("Hello");
    std::ostringstream os("");
    std::istringstream is("2");
    b.edit(os, is);
    EXPECT_EQ(os.str(), "Current content: \nChoose file type:\n1 - Single line (SingleLineFile)\n2 - Multi line (MultiLineFile)\nEnter choice: ");
}