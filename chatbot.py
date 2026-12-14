from groq import Groq

client = Groq(api_key="Put Your API Key Here")

def answer(prompt):
    try:
        completion = client.chat.completions.create(
            model="llama-3.1-8b-instant",
            messages=[
                {"role": "user", "content": f"{prompt}. Answer in 10 words or less."}
            ]
        )
        print(completion.choices[0].message.content)
        return completion.choices[0].message.content
    except Exception as e:
        print("ERROR:", e)
        return "I dont know that!"

if __name__ == "__main__":
    answer("who won men's icc odi 2019 world cup?")
