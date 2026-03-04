plugins {
    alias(libs.plugins.android.application)
}

android {

    namespace = "pro.syscall.rawnetguard"
    compileSdk = 34

    defaultConfig {
        applicationId = "pro.syscall.rawnetguard"
        minSdk = 24
        targetSdk = 34
        versionCode = 1
        versionName = "1.0"

        testInstrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"

        // ABI SUPPORT
        ndk {
            abiFilters += listOf(
                "arm64-v8a"
            )
        }
    }

    // KEYSTORE SIGNING
    signingConfigs {
        create("release") {
            storeFile = file("C:/Users/toxic/Downloads/SYSCALL_PROJECT/RawNetGuard/rawnetgaurd.jks")
            storePassword = "rawnetgaurd"
            keyAlias = "key0"
            keyPassword = "rawnetgaurd"
        }
    }

    buildTypes {
        release {
            isMinifyEnabled = false
            signingConfig = signingConfigs.getByName("release")

            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }

    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }

    buildFeatures {
        viewBinding = true
    }
}

dependencies {

    implementation(libs.appcompat)
    implementation(libs.material)
    implementation(libs.constraintlayout)

    testImplementation(libs.junit)
    androidTestImplementation(libs.ext.junit)
    androidTestImplementation(libs.espresso.core)
}