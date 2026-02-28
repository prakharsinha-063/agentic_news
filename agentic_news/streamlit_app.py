import streamlit as st
import uuid
import os
import streamlit.components.v1 as components

# Import local modules
from agents import graph
from ingestion import ingest_documents

st.set_page_config(page_title="NewsNexus AI", layout="wide")
st.title("📰 NewsNexus: Autonomous RAG Agents")
st.markdown("A multi-agent newsletter pipeline using LangGraph & Ollama.")

# Sidebar for PDF upload
with st.sidebar:
    st.header("1. Ingestion")
    uploaded_files = st.file_uploader("Upload Policy PDFs", accept_multiple_files=True, type="pdf")
    if st.button("Ingest PDFs into Chroma"):
        with st.spinner("Ingesting..."):
            pdf_dir = os.path.join(".data", "pdfs")
            os.makedirs(pdf_dir, exist_ok=True)
            for f in uploaded_files:
                with open(os.path.join(pdf_dir, f.name), "wb") as out:
                    out.write(f.read())
            
            # Simple error handling proxy
            try:
                ingest_documents()
                st.success("Ingestion complete. Added to VectorDB.")
            except Exception as e:
                st.error(f"Error during ingestion: {e}")

# Session State
if "thread_id" not in st.session_state:
    st.session_state.thread_id = str(uuid.uuid4())

if "logs" not in st.session_state:
    st.session_state.logs = []

col1, col2 = st.columns([1, 1.5])

with col1:
    st.header("2. Pipeline Control")
    topic = st.text_input("Enter Newsletter Topic:", placeholder="e.g. AI Act 2024")
    
    if st.button("Start AI Pipeline"):
        if topic:
            st.session_state.logs = []
            config = {"configurable": {"thread_id": st.session_state.thread_id}}
            initial_state = {"topic": topic}
            
            with st.spinner("Pipeline running..."):
                try:
                    for event in graph.stream(initial_state, config=config):
                        for node_name, node_state in event.items():
                            st.session_state.logs.append(f"✅ Node Finished: **{node_name.capitalize()}**")
                except Exception as e:
                    st.session_state.logs.append(f"❌ Pipeline Error: {e}")
                    
    st.markdown("### Agent Terminal Logs")
    log_container = st.container(height=300)
    with log_container:
        for log in st.session_state.logs:
            st.markdown(log)

with col2:
    st.header("3. Human-in-the-Loop")
    config = {"configurable": {"thread_id": st.session_state.thread_id}}
    
    current_state = None
    try:
        current_state = graph.get_state(config)
    except Exception:
        pass

    if current_state and current_state.next and "human_approval" in current_state.next:
        st.warning("⚠️ Pending Your Approval. The agent has generated a draft. Please review below.")
        draft_html = current_state.values.get("draft", "<p>No draft generated.</p>")
        
        # Display the HTML
        components.html(draft_html, height=400, scrolling=True)
        
        c0, c1, _ = st.columns([1,1,2])
        with c0:
            if st.button("✅ Approve & Publish"):
                st.session_state.logs.append("Human approved the draft.")
                # Resume graph execution
                with st.spinner("Publishing..."):
                    try:
                        for event in graph.stream(None, config=config):
                            for node_name, node_state in event.items():
                                st.session_state.logs.append(f"✅ Node Finished: **{node_name.capitalize()}**")
                        st.success("Published & Memorized successfully!")
                        st.rerun()
                    except Exception as e:
                        st.error(f"Publish Error: {e}")
        with c1:
            if st.button("❌ Reject"):
                st.session_state.logs.append("Human rejected the draft.")
                st.error("Draft rejected. Start a new pipeline with a refined topic.")
                
        st.markdown("---")
        feedback = st.text_input("Request Changes / Further Research:", placeholder="e.g. Search the PDF for more details", key="feedback_input")
        if st.button("🔄 Submit Feedback"):
            if feedback:
                st.session_state.logs.append(f"Human requested changes: {feedback}")
                # Inject feedback into state and resume
                graph.update_state(config, {"human_feedback": feedback}, as_node="human_approval")
                with st.spinner("Resuming pipeline..."):
                    try:
                        for event in graph.stream(None, config=config):
                            for node_name, node_state in event.items():
                                st.session_state.logs.append(f"✅ Node Finished: **{node_name.capitalize()}**")
                        st.rerun()
                    except Exception as e:
                        st.error(f"Pipeline Error: {e}")
                
    elif current_state and not current_state.next and "draft" in current_state.values:
        st.success("Draft is Published")
        components.html(current_state.values["draft"], height=400, scrolling=True)
        st.download_button("Export as HTML", data=current_state.values["draft"], file_name="newsletter.html")
        st.download_button("Export as TXT", data=current_state.values["draft"], file_name="newsletter.txt")
    else:
        st.info("Pipeline is idle. Fill out step 2 to begin.")
