POWERSHELL = powershell -NoProfile -ExecutionPolicy Bypass
EXE        = ../build/lab_7.exe
TEST_DIR   = test_data

.PHONY: all test data clean

all: test

data: $(TEST_DIR)

# Данные перегенерируются, только если скрипт новее папки test_data
$(TEST_DIR): make_test_data.ps1
	$(POWERSHELL) -File make_test_data.ps1

test: $(TEST_DIR)
	$(POWERSHELL) -File run_tests.ps1 -Exe $(EXE) -TestDir $(TEST_DIR)

clean:
	$(POWERSHELL) -Command "if (Test-Path '$(TEST_DIR)') { Remove-Item -Recurse -Force '$(TEST_DIR)' }"