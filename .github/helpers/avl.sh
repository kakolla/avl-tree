#!/bin/bash

# This script will compile each command and run each executable set within TODO.
# The program output is shown after running normally and with Valgrind.
# It will also parse compile warnings and errors, then give a prettified output.
# Ideal to use if students are writing test cases in plain C++ or using GTEST (both without the cmake scaffolding suite)
# If you are using a Makefile or have advanced compilation needs, you may need to edit the "cmd" variable within the for-loop as well

echo ""
echo "Compiling..."
echo ""

cd avlbst_testcase_builder
test_directories=("bst_test" "avl_test")

build_failed=0
build_success_counter=0
compile_errors=0
valgrind_errors=0

rm -rf diagnostics.txt
make clean # In case student pushes an exe by accident

for testDIR in ${test_directories[@]}; do # Loop over the make targets and compile them one-by-one. Also output each result into diagnostics.txt
    make $testDIR 2> >(tee -a diagnostics.txt >&2) # -a Appends to file
    if [ "${PIPESTATUS[0]}" -ne "0" ] ; then # Unsuccessful compilation
        ((compile_errors++))
    else
        ((build_success_counter++))
    fi
done

if [ $build_success_counter -eq 0 ] ; then # Nothing compiled correctly
    echo "::error::Code did not compile!"
    echo -e "## \xF0\x9F\x9A\xA8\xF0\x9F\x9A\xA8 Code did not compile!! Your grade is currently a 0!! \xF0\x9F\x98\xAD\xF0\x9F\x98\xAD" >> ${GITHUB_STEP_SUMMARY}
    echo "### Build Log"  >> ${GITHUB_STEP_SUMMARY}
    echo -n "<pre>" >> ${GITHUB_STEP_SUMMARY}
    cat diagnostics.txt >> ${GITHUB_STEP_SUMMARY}
    echo "</pre>" >> ${GITHUB_STEP_SUMMARY}
    build_failed=1
elif [ $compile_errors -ne 0 ] ; then # Something compiled correctly but not all test directories
    echo "::error::Some code did not compile!"
fi

cd ..

chmod +x ./.github/helpers/diagnostics-json.py # Give necessary permissions for script to run
python3 ./.github/helpers/diagnostics-json.py # Parse/convert compilation warnings and errors into JSON for Build Annotations workflow
if [[ "$build_failed" == 1 ]] ; then
	exit 1
fi

cd avlbst_testcase_builder

# Run test files
echo ""
echo -e "Running your test files..."
echo ""

echo -e "make valgrind"

echo -e "Output from running make valgrind:"
echo -e "### Output from running \`make valgrind\`" >> ${GITHUB_STEP_SUMMARY}
echo -en "<details closed><summary>Click Here</summary><pre>" >> ${GITHUB_STEP_SUMMARY}
make valgrind 2>&1 | tee -a ${GITHUB_STEP_SUMMARY} # Show the output in both terminal and summary for GitHub Actions
echo -e "</pre></details>\n" >> ${GITHUB_STEP_SUMMARY}
echo ""
if [ "${PIPESTATUS[0]}" -ne "0" ] ; then # Error, then increment this so process exits with error code 1 (makes X appear on GitHub report)
    ((valgrind_errors++))
fi

echo "If you prefer to see the full terminal output, click on the build tab on the left, go to Build and run tests, and scroll through the output." >> ${GITHUB_STEP_SUMMARY}

echo -e "\n## Compiler Errors & Warnings" >> ${GITHUB_STEP_SUMMARY}
if [ $compile_errors -ne 0 ] ; then
	echo -e "\xF0\x9F\x9A\xA8 Some code did not compile. Your grade may be a 0 on all associated tests!" >> ${GITHUB_STEP_SUMMARY}
fi
if [ $valgrind_errors -ne 0 ] ; then
    echo -e "\xE2\x9A\xA0 There are errors and/or warnings from running `make valgrind`" >> ${GITHUB_STEP_SUMMARY}
fi
if grep -q warning diagnostics.txt || [ $compile_errors -ne 0 ] ; then
	echo -e "\xE2\x9A\xA0 There are compiler warnings\n" >> ${GITHUB_STEP_SUMMARY}
	echo -en "<details closed><summary>Build Log</summary><pre>" >> ${GITHUB_STEP_SUMMARY}
	cat diagnostics.txt >> ${GITHUB_STEP_SUMMARY}
	echo -e "</pre></details>\n" >> ${GITHUB_STEP_SUMMARY}
else
	echo -e "\xE2\x9C\x85 There were no compiler warnings\n" >> ${GITHUB_STEP_SUMMARY}
fi
if [[ $compile_errors -ne 0 || $valgrind_errors -ne 0 ]] ; then # If only some stuff compiled correctly or there was a Valgrind error
	exit 1 # Makes GitHub Actions show an X instead of checkmark
fi