#include <gtest/gtest.h>
#include <web_common/error.h>

using namespace web_common;

TEST(ErrorTest, InitiallyNoErrors) 
{
    Error err;
    EXPECT_FALSE(err.HasErrors());
    EXPECT_EQ(err.LastError(), return_code::ErrorType::OK);
}

TEST(ErrorTest, AddErrorAddsNonOk) 
{
    Error err;
    err.AddError(return_code::ErrorType::ERROR_UNKNOWN);
    EXPECT_TRUE(err.HasErrors());
    EXPECT_EQ(err.LastError(), return_code::ErrorType::ERROR_UNKNOWN);
}

TEST(ErrorTest, AddErrorWithOkDoesNothing) 
{
    Error err;
    err.AddError(return_code::ErrorType::OK);
    EXPECT_FALSE(err.HasErrors());
    EXPECT_EQ(err.LastError(), return_code::ErrorType::OK);
}

TEST(ErrorTest, LastErrorReturnsLastAdded) 
{
    Error err;
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
    EXPECT_EQ(err.LastError(), return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
}

TEST(ErrorTest, HasErrorsReturnsTrueWhenErrorsPresent) 
{
    Error err;
    EXPECT_FALSE(err.HasErrors());
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
    EXPECT_TRUE(err.HasErrors());
}

TEST(ErrorTest, ClearErrorRemovesAllErrors) 
{
    Error err;
    err.AddError(return_code::ErrorType::ERROR_UNKNOWN);
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    ASSERT_TRUE(err.HasErrors());

    err.ClearError();
    EXPECT_FALSE(err.HasErrors());
    EXPECT_EQ(err.LastError(), return_code::ErrorType::OK);
}

TEST(ErrorTest, MultipleErrorsOrderPreserved) 
{
    Error err;
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
    err.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);

    EXPECT_TRUE(err.HasErrors());
    EXPECT_EQ(err.LastError(), return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
}

TEST(ErrorTest, CopyConstructorCopiesErrors) 
{
    Error err1;
    err1.AddError(return_code::ErrorType::ERROR_UNKNOWN);
    Error err2(err1);
    EXPECT_TRUE(err2.HasErrors());
    EXPECT_EQ(err2.LastError(), return_code::ErrorType::ERROR_UNKNOWN);
}

TEST(ErrorTest, CopyAssignmentCopiesErrors) 
{
    Error err1;
    err1.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
    Error err2;
    err2 = err1;
    EXPECT_TRUE(err2.HasErrors());
    EXPECT_EQ(err2.LastError(), return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
}

TEST(ErrorTest, MoveConstructorTransfersErrors)
{
    Error err1;
    err1.AddError(return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    Error err2(std::move(err1));
    EXPECT_TRUE(err2.HasErrors());
    EXPECT_EQ(err2.LastError(), return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
}

TEST(ErrorTest, MoveAssignmentTransfersErrors) 
{
    Error err1;
    err1.AddError(return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
    Error err2;
    err2 = std::move(err1);
    EXPECT_TRUE(err2.HasErrors());
    EXPECT_EQ(err2.LastError(), return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
}