import pandas as pd
import requests
import os
import time
from dotenv import load_dotenv

# Load environment variables from .env file
load_dotenv()

# Get ThingsBoard access token
TOKEN = os.getenv("THINGSBOARD_TOKEN")

print("ThingsBoard Token:", TOKEN is not None)
print("Token length:", len(TOKEN) if TOKEN else 0)

if not TOKEN:
    raise ValueError("THINGSBOARD_TOKEN not found")

# Thingsboard Cloud URL
URL = f"https://eu.thingsboard.cloud/api/v1/{TOKEN}/telemetry"

# Load the Triad dataset
data = pd.read_csv("data/triad_data.csv")

# Display the dataset
#print(data.head())

# Display the column names
#print(data.columns.tolist())

# Display dataset dimensions
#print("Dataset shape:", data.shape)

#sample = data.iloc[0] 
#sample_type = sample["Object"]
#spectral_data = sample.drop("Object").to_dict()

# payload = {
#    "sample_type": sample_type,
#    **spectral_data
#}

#print(payload)

# Process every sample in the dataset
for index, sample in data.iterrows():

    sample_type = sample["Object"]
    # Extract spectral measurements
    spectral_data = sample.drop("Object").to_dict()

    payload = {
        "sample_type": sample_type,
        **spectral_data
    }

    print(f"\nSending sample {index + 1}: {sample_type}")

    try:
        response = requests.post(
            URL,
            json=payload,
            timeout=15 
        )

        response.raise_for_status() # Raise an error for bad responses 

        print("Sample sent successfully!")
        print("HTTP status:", response.status_code)

    except requests.exceptions.RequestException as error:
        print("Error sending sample:", error)
        break # Stop processing further samples if an error occurs

    time.sleep(1) # Delay between requests to avoid overwhelming the server      
print("\nTransmission completed.")

    #print(f"\nSample {index + 1}: {sample_type}")
    #print(payload)
