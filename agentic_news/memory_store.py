import os
from langchain_community.embeddings import OllamaEmbeddings
from langchain_community.vectorstores import Chroma

MEMORY_DB_DIR = os.path.join(os.path.dirname(__file__), ".data", "memory_db")

def get_memory_store():
    # Attempting connection inside the function allows runtime error handling
    embeddings = OllamaEmbeddings(model="nomic-embed-text")
    vector_store = Chroma(
        collection_name="agent_memory",
        embedding_function=embeddings,
        persist_directory=MEMORY_DB_DIR
    )
    return vector_store

def add_memory(topic: str, summary: str):
    store = get_memory_store()
    store.add_texts(texts=[summary], metadatas=[{"topic": topic}])

def check_memory(topic: str) -> str:
    """Returns prior research summary if the topic is found in the memory store, indicating it was recently covered.
    Returns empty string if not found.
    """
    store = get_memory_store()
    try:
        results = store.similarity_search_with_score(topic, k=1)
        # Using a simple threshold for similarity in Chroma (L2 distance is default, lower is better)
        if results and len(results) > 0:
            doc, score = results[0]
            if score < 1.2: # Tuned threshold for nomic embeddings
                 return f"Previously covered topic '{doc.metadata.get('topic')}': {doc.page_content}"
    except Exception as e:
         print(f"Memory check error: {e}")
         return ""
    return ""
