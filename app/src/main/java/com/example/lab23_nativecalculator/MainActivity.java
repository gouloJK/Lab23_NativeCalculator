// Package declaration
package com.example.lab23_nativecalculator;

// Android framework imports
import androidx.appcompat.app.AppCompatActivity;
import android.graphics.Color;
import android.os.Bundle;
import android.widget.TextView;

public class MainActivity extends AppCompatActivity {

    // =============================================
    // LAB 23: SECURITY NATIVE METHOD
    // =============================================
    // Evaluates the runtime environment for security threats
    // Returns: true if threats detected, false if environment is clean
    public native boolean evaluateEnvironmentSecurity();

    // =============================================
    // LAB 22: COMPUTATION NATIVE METHODS
    // =============================================
    // Returns engine initialization status
    public native String getEngineStatus();

    // Calculates base^exponent with error handling
    public native int computePower(int base_value, int exponent_value);

    // Reverses the provided text string
    public native String reverseText(String input_string);

    // Calculates average of integer array values
    public native int calculateArrayAverage(int[] data_array);

    // =============================================
    // NATIVE LIBRARY LOADING
    // =============================================
    // Loads the compiled .so library at class initialization time
    // The library name must match CMakeLists.txt project name
    static {
        System.loadLibrary("lab23_nativecalculator");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Get references to all UI elements
        TextView security_banner = findViewById(R.id.security_banner);
        TextView engine_status = findViewById(R.id.engine_status);
        TextView power_result = findViewById(R.id.power_result);
        TextView text_result = findViewById(R.id.text_result);
        TextView array_result = findViewById(R.id.array_result);

        // =============================================
        // LAB 23: EXECUTE SECURITY CHECK FIRST
        // =============================================
        boolean is_environment_unsafe = evaluateEnvironmentSecurity();

        if (is_environment_unsafe) {
            // Security threat detected - enter lockdown mode
            activateLockdownMode(security_banner, engine_status,
                    power_result, text_result, array_result);
        } else {
            // Environment is verified safe - run all computations
            runNormalComputations(security_banner, engine_status,
                    power_result, text_result, array_result);
        }
    }

    // =============================================
    // LOCKDOWN MODE: Block all sensitive operations
    // =============================================
    private void activateLockdownMode(TextView security_banner,
                                      TextView engine_status,
                                      TextView power_result,
                                      TextView text_result,
                                      TextView array_result) {

        // Display prominent security warning
        security_banner.setText("⚠ SECURITY BREACH DETECTED ⚠\nEnvironment is not trusted");
        security_banner.setTextColor(Color.parseColor("#FFFFFF"));
        security_banner.setBackgroundColor(Color.parseColor("#D32F2F"));

        // Lock all computation outputs
        engine_status.setText("🔒 ENGINE LOCKED - Security Protocol Active");
        engine_status.setTextColor(Color.parseColor("#FF5252"));

        power_result.setText("🔒 Power computation blocked");
        power_result.setTextColor(Color.parseColor("#FF5252"));

        text_result.setText("🔒 Text processing disabled");
        text_result.setTextColor(Color.parseColor("#FF5252"));

        array_result.setText("🔒 Array analysis suspended");
        array_result.setTextColor(Color.parseColor("#FF5252"));
    }

    // =============================================
    // NORMAL MODE: Execute all computation functions
    // =============================================
    private void runNormalComputations(TextView security_banner,
                                       TextView engine_status,
                                       TextView power_result,
                                       TextView text_result,
                                       TextView array_result) {

        // Display safe environment confirmation
        security_banner.setText("✅ Environment Verified Safe ✅");
        security_banner.setTextColor(Color.parseColor("#FFFFFF"));
        security_banner.setBackgroundColor(Color.parseColor("#2E7D32"));

        // === Test 1: Engine Status ===
        String status_message = getEngineStatus();
        engine_status.setText(status_message);

        // === Test 2: Power Calculation ===
        int base = 4;
        int exponent = 6;
        int power = computePower(base, exponent);

        if (power >= 0) {
            power_result.setText("4^6 = " + power);
        } else {
            power_result.setText("Error code: " + power);
        }

        // === Test 3: Text Reversal ===
        String original_text = "Cross-Platform Computing";
        String reversed_text = reverseText(original_text);
        text_result.setText("Original: " + original_text +
                "\nReversed: " + reversed_text);

        // === Test 4: Array Average ===
        int[] numbers = {85, 92, 78, 96, 88, 73, 90};
        int average = calculateArrayAverage(numbers);
        array_result.setText("Array Average: " + average);
    }
}