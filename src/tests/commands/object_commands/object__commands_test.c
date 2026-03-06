// Test(test, catFile, .init = globalSetup) {

//     StringBuilder stdoutBuffer = emptyStringBuilder();
//     gitInitSetup(&stdoutBuffer);
//     char* objectFilePath = createObjectSetup(testHashObject);

//     const char* command[] = {"git", "cat-file", "-p", testHashObject.expectedHash };
//     int result = runCommand(4, command, &stdoutBuffer );
//     freeStringBuilder(stdoutBuffer);
//     assertRunCommandSuccessful(result);

//     FILE* objectFileRead = fopen(objectFilePath, "r");
//     cr_assert_not_null(objectFileRead, "Expected object file %s to exist", objectFilePath);
//     free(objectFilePath);
    
//     fseek(objectFileRead, 0, SEEK_END);
//     long fileSize = ftell(objectFileRead);
//     fseek(objectFileRead, 0, SEEK_SET);
    
//     char* buffer = malloc(fileSize + 1);
//     fread(buffer, 1, fileSize, objectFileRead);
//     buffer[fileSize] = '\0';
    
//     cr_assert_str_eq(buffer, testHashObject.content, "Expected cat-file to output '%s' but got '%s'",
//         testHashObject.content, buffer);

//     free(buffer);
//     fclose(objectFileRead);

// }
